#include <Arduino.h>
/*
 * =====================================================================
 *  HEALTH MONITOR WITH MAX30102 – GIÁM SÁT NHỊP TIM & SpO2, CẢNH BÁO BẰNG CÒI
 *  MAX30102 + ESP32 + OLED + Web (mạng local hoặc qua server trung gian MQTT)
 * =====================================================================
 *  Thuật toán đo (giữ nguyên từ code ThingSpeak của nhóm):
 *   - Phát hiện ngón tay có trễ (60000 / 45000) + chống dội (100 ms / 300 ms)
 *   - BPM: tìm đỉnh tâm thu trên sóng đã lọc (BeatDetector, thay checkForBeat vì checkForBeat
 *          bỏ sót nhịp khi tín hiệu mạnh), tính theo số mẫu (100 Hz), loại nhịp lệch > 15 BPM,
 *          trung bình 10 nhịp, số hiển thị tiến dần 1 BPM/giây
 *   - SpO2: thuật toán Maxim (spo2_algorithm.h) trên 100 mẫu @ 25 Hz,
 *           tính lại mỗi giây, loại giá trị nhảy > 4 %, trung bình 5 lần
 *   - Sóng PPG: lọc trung vị 5 mẫu + thông dải Butterworth 0.5–4 Hz (ppg_filter.h) -> OLED + web
 *  Bổ sung so với bản ThingSpeak:
 *   - Bỏ ThingSpeak, đẩy dữ liệu lên WEB (local 192.168.4.1 + server MQTT)
 *   - Cảnh báo vượt ngưỡng (còi + web), ngưỡng chỉnh được trên web
 *   - Tỉ số R + SpO2 theo hồi quy tuyến tính (tham khảo, hiệu chuẩn trên web)
 *   - LỊCH SỬ ĐO lưu trong flash ESP32 (LittleFS), mọi máy xem chung (local + từ xa).
 *     Giờ đo: lấy từ Internet (NTP) khi có mạng, hoặc từ đồng hồ của máy mở web.
 *
 *  Nối dây: MAX30102 & OLED: VCC->3V3, GND->GND, SDA->GPIO21, SCL->GPIO22
 *           Buzzer (+)->GPIO32 (PCB: câu D34->D32), (-)->GND      LED nguồn -> GPIO5 (qua điện trở 220 Ω)
 *  Cấu hình WiFi / mã thiết bị / chân: tab config.h
 *
 *  ARDUINO IDE: Board "ESP32 Dev Module". Thư viện: SparkFun MAX3010x, WebSockets (Markus Sattler),
 *               PubSubClient (Nick O'Leary), Adafruit SSD1306 (+ Adafruit GFX)
 */

#include <WiFi.h>
#include <WebServer.h>
#include <WebSocketsServer.h>
#include <PubSubClient.h>
#include <Preferences.h>
#include <ESPmDNS.h>
#include <Wire.h>
#include <LittleFS.h>           // bộ nhớ flash lưu lịch sử đo
#include <time.h>
#include <sys/time.h>
#include "mbedtls/base64.h"
#include "config.h"
#include "web_page.h"           // trang web (biến index_html)
#include "MAX30105.h"
#include "heartRate.h"
#include "spo2_algorithm.h"     // thuật toán SpO2 của Maxim
#undef BUFFER_SIZE              // spo2_algorithm.h định nghĩa macro này, bỏ đi để tránh trùng tên

// ---- Khai báo trước các hàm (để biên dịch như file C++ chuẩn trên PlatformIO) ----
int bpmOut();
int bpmMedian();
float spo2Out();
void startBeep();
void resetBPM();
void resetMeasurements();
void addValidSpO2(int value);
void runSpO2();
void pushSpO2Sample(uint32_t ir, uint32_t red);
void processSample(uint32_t ir, uint32_t red);
float computeR();
bool clockValid();
String dayKeyOf(time_t t);
String dayPath(const String& d);
String histDays(int maxN);
void histCleanup();
void histFlush();
void histTick();
void histSendText(const char* txt, size_t len);
void histStart(const String& day, const String& q, uint8_t via, uint8_t num);
void histStep();
void loadConfig();
void saveConfig();
int cfgJson(char* buf, size_t n);
void publishConfig();
bool jsonNum(const String& m, const char* key, float& out);
String jsonStr(const String& m, const char* key);
void handleCommand(const uint8_t* payload, size_t len, uint8_t via, uint8_t num);
void onWsEvent(uint8_t num, WStype_t type, uint8_t* payload, size_t len);
void onMqttMessage(char* topic, byte* payload, unsigned int len);
void sendData();
void everySecond();
void updateBuzzer();
bool wifiConfigured(int i);
bool anyWifiConfigured();
void tryNextWifi();
void stopTrying(const char* why);
void wifiLoop();
void mqttLoop();
void setup();
void loop();

WebServer        server(80);
WebSocketsServer ws(81);
WiFiClient       net;
PubSubClient     mqtt(net);
Preferences      prefs;
MAX30105         particleSensor;
bool             sensorOk = false;

String T_DATA, T_CFG, T_CMD, T_STATUS, T_HIST;    // các topic MQTT

// ---------------- Cấu hình (lưu trong flash, sửa được từ web) ----------------
struct Config {
  float a, b;                 // SpO2 hồi quy = a·R + b  (a: hệ số góc, b: hệ số chặn)
  int   bpmLo, bpmHi, spo2Lo; // ngưỡng cảnh báo
  bool  buzz;                 // bật còi
  bool  beatBeep;             // bíp ngắn theo mỗi nhịp tim
} cfg;

// =====================================================================
//  BIẾN ĐO – theo code của nhóm
// =====================================================================
const unsigned long SAMPLE_RATE_HZ = 100;   // 400 Hz / trung bình 4 = 100 Hz
const byte DOWNSAMPLE = 4;                   // gộp 4 mẫu -> 25 Hz cho SpO2 và sóng OLED

// ---- Ngón tay: hysteresis + debounce ----
const uint32_t FINGER_ON_THRESHOLD  = 60000;
const uint32_t FINGER_OFF_THRESHOLD = 45000;
const byte FINGER_ON_CONFIRM_SAMPLES  = 10;  // 100 ms
const byte FINGER_OFF_CONFIRM_SAMPLES = 30;  // 300 ms
bool fingerPresent = false;
byte fingerOnCount = 0, fingerOffCount = 0;

// ---- BPM ----
const byte  RATE_SIZE       = 10;      // trung bình 10 nhịp gần nhất
const float BPM_MAX_JUMP    = 15.0f;   // lệch quá 15 BPM so với trung bình -> bỏ qua
const byte  BPM_MAX_REJECTS = 5;       // bỏ tối đa 5 nhịp liên tiếp rồi chấp nhận lại
const unsigned long BPM_SHOW_STEP_MS = 1000;
// ---- Hiển thị BPM: chạy số vài giây đầu, sau đó GIỮ ỔN ĐỊNH (chỉnh trong config.h) ----
#ifndef BPM_SETTLE_S
#define BPM_SETTLE_S   3     // số giây đầu (kể từ khi có BPM) cho phép số chạy theo giá trị đo
#endif
#ifndef BPM_HOLD_BAND
#define BPM_HOLD_BAND  5     // sau đó chỉ đổi số khi giá trị đo lệch >= 5 BPM ...
#endif
#ifndef BPM_HOLD_S
#define BPM_HOLD_S     5     // ... liên tục 5 giây (tức nhịp tim thật sự thay đổi)
#endif
#ifndef SPO2_MODE
#define SPO2_MODE      0     // 0 = SpO2 theo thuật toán Maxim, 1 = theo công thức a·R + b (chỉnh trong config.h)
#endif
int   bpmSettleLeft = BPM_SETTLE_S, bpmDiffSec = 0;
bool  bpmLocked = false;
float bpmRej[BPM_MAX_REJECTS];         // các nhịp bị loại liên tiếp (để nhận ra nhịp tim thật đã đổi)
byte rates[RATE_SIZE] = {0};
byte rateSpot = 0, validRateCount = 0, bpmRejects = 0;
unsigned long sampleCount = 0, lastBeatSample = 0, lastShownUpdate = 0;
int  beatAvg = 0, beatShown = 0;
bool haveValidBPM = false;

// ---- SpO2 (Maxim) ----
const int32_t SPO2_BUFFER_SIZE = 100;  // 100 mẫu @ 25 Hz = 4 giây
const int     SPO2_STEP = 25;          // tính lại mỗi 25 mẫu (1 giây)
uint32_t irBuffer[SPO2_BUFFER_SIZE], redBuffer[SPO2_BUFFER_SIZE];
int32_t  bufferCount = 0;
int      spo2Since = 0;
uint32_t accIR = 0, accRed = 0;
byte     accN = 0;
int32_t  rawSpO2 = 0, algorithmHeartRate = 0;
int8_t   validSpO2 = 0, validAlgorithmHeartRate = 0;
const byte SPO2_AVG_SIZE = 5;
int  spo2History[SPO2_AVG_SIZE] = {0};
byte spo2HistoryCount = 0, spo2HistoryIndex = 0;
int  spo2Display = 0;
bool haveValidSpO2 = false;

uint32_t lastIR = 0, lastRed = 0;

// ---- Tỉ số R (cửa sổ 4 s @ 100 Hz) cho hồi quy tuyến tính ----
const int RWIN = SAMPLE_RATE_HZ * 4;
uint32_t  winIr[RWIN], winRed[RWIN];
int       winHead = 0, winCount = 0;
float     rNow = -1, spo2Lin = -1;

// ---- Gói dữ liệu gửi lên web ----
const int BATCH = 10;                  // 10 mẫu / gói -> 10 gói / giây
uint32_t  irB[BATCH], redB[BATCH];
int       nB = 0;

// ---- Báo động + còi ----
bool     alarmOn = false;
uint8_t  alarmWhy = 0;                 // bit0: nhịp tim thấp, bit1: nhịp tim cao, bit2: SpO2 thấp
int      overCnt = 0, okCnt = 0;
uint32_t mutedUntil = 0, beepUntil = 0;
bool     beatFlag = false, measurementBeeped = false;
const unsigned long BEEP_DURATION_MS = 180;

// Giá trị đang hiển thị (dùng chung cho OLED, web, cảnh báo)
int   bpmOut()  { return (haveValidBPM && beatShown > 0) ? beatShown : 0; }
float spo2Out() { return haveValidSpO2 ? (float)spo2Display : -1.0f; }

void startBeep() { if (cfg.buzz) beepUntil = millis() + BEEP_DURATION_MS; }

#include "oled_display.h"    // màn hình OLED (tab oled_display.h)
#include "ppg_filter.h"      // bộ lọc sóng + phát hiện nhịp tim

BeatDetector beatDet;          // phát hiện đỉnh tâm thu trên sóng đã lọc

// =====================================================================
//  ĐO: các hàm giữ nguyên logic code của nhóm
// =====================================================================
void resetBPM() {
  lastBeatSample = 0; beatAvg = 0; beatShown = 0; bpmRejects = 0;
  haveValidBPM = false; rateSpot = 0; validRateCount = 0;
  for (byte i = 0; i < RATE_SIZE; i++) rates[i] = 0;
  bpmSettleLeft = BPM_SETTLE_S; bpmDiffSec = 0; bpmLocked = false;
}

// Trung vị các nhịp đã lưu: không bị 1–2 nhịp lệch (cử động, sai số lấy mẫu) kéo lệch như trung bình cộng
int bpmMedian() {
  byte n = validRateCount, t[RATE_SIZE];
  if (n == 0) return 0;
  for (byte i = 0; i < n; i++) t[i] = rates[i];
  for (byte i = 1; i < n; i++) { byte k = t[i]; int j = i - 1; while (j >= 0 && t[j] > k) { t[j + 1] = t[j]; j--; } t[j + 1] = k; }
  return (n % 2) ? t[n / 2] : (t[n / 2 - 1] + t[n / 2] + 1) / 2;
}

void resetMeasurements() {
  measurementBeeped = false;
  resetBPM();
  sampleCount = 0;
  oledResetWave();
  beatDet.reset();
  bufferCount = 0; spo2Since = 0; accIR = accRed = 0; accN = 0;
  rawSpO2 = 0; validSpO2 = 0; algorithmHeartRate = 0; validAlgorithmHeartRate = 0;
  spo2HistoryCount = 0; spo2HistoryIndex = 0; spo2Display = 0; haveValidSpO2 = false;
  for (byte i = 0; i < SPO2_AVG_SIZE; i++) spo2History[i] = 0;
  winHead = winCount = 0; rNow = spo2Lin = -1;
}

void addValidSpO2(int value) {
  if (value < 70 || value > 100) return;
  if (spo2HistoryCount >= 3 && abs(value - spo2Display) > 4) {
    Serial.printf("SpO2 jump ignored: %d\n", value);
    return;
  }
  spo2History[spo2HistoryIndex] = value;
  spo2HistoryIndex = (spo2HistoryIndex + 1) % SPO2_AVG_SIZE;
  if (spo2HistoryCount < SPO2_AVG_SIZE) spo2HistoryCount++;
  long sum = 0;
  for (byte i = 0; i < spo2HistoryCount; i++) sum += spo2History[i];
  spo2Display = (int)((sum + spo2HistoryCount / 2) / spo2HistoryCount);
  haveValidSpO2 = true;
}

void runSpO2() {
  maxim_heart_rate_and_oxygen_saturation(irBuffer, SPO2_BUFFER_SIZE, redBuffer,
                                         &rawSpO2, &validSpO2, &algorithmHeartRate, &validAlgorithmHeartRate);
  // SPO2_MODE 0: hiển thị SpO2 của Maxim. SPO2_MODE 1: Maxim chỉ in ra Serial để so sánh
  if (validSpO2 == 1 && SPO2_MODE == 0) addValidSpO2((int)rawSpO2);
}

// 1 mẫu SpO2 đã về 25 Hz, buffer trượt 100 mẫu
void pushSpO2Sample(uint32_t ir, uint32_t red) {
  if (bufferCount < SPO2_BUFFER_SIZE) {
    irBuffer[bufferCount] = ir; redBuffer[bufferCount] = red;
    if (++bufferCount == SPO2_BUFFER_SIZE) { runSpO2(); spo2Since = 0; }
    return;
  }
  memmove(irBuffer,  irBuffer + 1,  (SPO2_BUFFER_SIZE - 1) * sizeof(uint32_t));
  memmove(redBuffer, redBuffer + 1, (SPO2_BUFFER_SIZE - 1) * sizeof(uint32_t));
  irBuffer[SPO2_BUFFER_SIZE - 1] = ir; redBuffer[SPO2_BUFFER_SIZE - 1] = red;
  if (++spo2Since >= SPO2_STEP) { spo2Since = 0; runSpO2(); }
}

// Xử lý đúng 1 mẫu thật từ FIFO (100 Hz)
void processSample(uint32_t ir, uint32_t red) {
  lastIR = ir; lastRed = red;

  // ---------- Phát hiện ngón tay (hysteresis + debounce) ----------
  if (!fingerPresent) {
    fingerOffCount = 0;
    if (ir >= FINGER_ON_THRESHOLD) { if (fingerOnCount < FINGER_ON_CONFIRM_SAMPLES) fingerOnCount++; }
    else fingerOnCount = 0;
    if (fingerOnCount < FINGER_ON_CONFIRM_SAMPLES) return;
    resetMeasurements();
    fingerPresent = true; fingerOnCount = fingerOffCount = 0;
    startBeep();                                  // bíp khi đặt tay
    Serial.println("Finger detected stably.");
  } else {
    if (ir <= FINGER_OFF_THRESHOLD) { if (fingerOffCount < FINGER_OFF_CONFIRM_SAMPLES) fingerOffCount++; }
    else fingerOffCount = 0;
    if (fingerOffCount >= FINGER_OFF_CONFIRM_SAMPLES) {
      fingerPresent = false; fingerOnCount = fingerOffCount = 0;
      resetMeasurements();
      Serial.println("Finger removed stably; measurements reset.");
      return;
    }
  }

  sampleCount++;

  // ---------- Sóng PPG cho OLED ----------
  oledSample(ir);

  // ---------- Cửa sổ 4 s để tính tỉ số R (hồi quy) ----------
  winIr[winHead] = ir; winRed[winHead] = red;
  winHead = (winHead + 1) % RWIN;
  if (winCount < RWIN) winCount++;

  // ---------- BPM ----------
  if (beatDet.step((float)ir, SAMPLE_RATE_HZ)) {      // trước đây: checkForBeat((long)ir)
    oledBeat();
    beatFlag = true;
    if (lastBeatSample != 0) {
      unsigned long deltaSamples = sampleCount - lastBeatSample;
      if (deltaSamples > 0) {
        float bpm = 60.0f * SAMPLE_RATE_HZ / (float)deltaSamples;
        bool inRange = (bpm >= 40.0f && bpm <= 200.0f);
        bool outlier = inRange && validRateCount >= 3 && fabsf(bpm - (float)beatAvg) > BPM_MAX_JUMP;
        if (outlier) {
          bpmRej[bpmRejects++] = bpm;
          if (bpmRejects < BPM_MAX_REJECTS) {
            Serial.printf("BPM outlier ignored: %.1f\n", bpm);
          } else {
            // Đã loại 5 nhịp liên tiếp. Nếu 5 nhịp đó GẦN NHAU (lệch <= 10 BPM) -> nhịp tim thật đã đổi -> học lại.
            // Nếu chúng lộn xộn -> chỉ là nhiễu do cử động -> giữ nguyên giá trị cũ.
            float lo = bpmRej[0], hi = bpmRej[0];
            for (byte i = 1; i < BPM_MAX_REJECTS; i++) { lo = fminf(lo, bpmRej[i]); hi = fmaxf(hi, bpmRej[i]); }
            bpmRejects = 0;
            if (hi - lo <= 10.0f) {
              validRateCount = 0; rateSpot = 0;
              for (byte i = 0; i < BPM_MAX_REJECTS; i++) {
                rates[rateSpot] = (byte)(bpmRej[i] + 0.5f);
                rateSpot = (rateSpot + 1) % RATE_SIZE; validRateCount++;
              }
              beatAvg = bpmMedian();
              Serial.printf("BPM doi that -> hoc lai: %d\n", beatAvg);
            } else {
              Serial.println("BPM: 5 nhip nhieu lien tiep -> giu gia tri cu");
            }
          }
        } else if (inRange) {
          bpmRejects = 0;
          rates[rateSpot] = (byte)(bpm + 0.5f);
          rateSpot = (rateSpot + 1) % RATE_SIZE;
          if (validRateCount < RATE_SIZE) validRateCount++;
          beatAvg = bpmMedian();
          haveValidBPM = true;
        }
      }
    }
    lastBeatSample = sampleCount;
  }
  // Quá 5 giây không có nhịp -> BPM không còn hợp lệ
  if (haveValidBPM && (sampleCount - lastBeatSample) > 5UL * SAMPLE_RATE_HZ) resetBPM();

  // ---------- SpO2: gộp 4 mẫu -> 25 Hz ----------
  accIR += ir; accRed += red;
  if (++accN >= DOWNSAMPLE) {
    pushSpO2Sample(accIR / DOWNSAMPLE, accRed / DOWNSAMPLE);
    accIR = accRed = 0; accN = 0;
  }
}

// ---------------- Tỉ số R = (AC_red/DC_red)/(AC_ir/DC_ir) cho hồi quy ----------------
float computeR() {
  if (winCount < RWIN) return -1;
  static int64_t csI[RWIN + 1], csR[RWIN + 1];
  csI[0] = csR[0] = 0;
  for (int i = 0; i < RWIN; i++) {
    int k = (winHead + i) % RWIN;
    csI[i + 1] = csI[i] + winIr[k];
    csR[i + 1] = csR[i] + winRed[k];
  }
  double dcI = (double)csI[RWIN] / RWIN, dcR = (double)csR[RWIN] / RWIN;
  const int h = SAMPLE_RATE_HZ / 2;
  double sI = 0, sR = 0; int n = 0;
  for (int i = h; i < RWIN - h; i++) {
    int k = (winHead + i) % RWIN;
    double dI = winIr[k]  - (double)(csI[i + h] - csI[i - h]) / (2 * h);
    double dR = winRed[k] - (double)(csR[i + h] - csR[i - h]) / (2 * h);
    sI += dI * dI; sR += dR * dR; n++;
  }
  double acI = sqrt(sI / n), acR = sqrt(sR / n);
  if (acI < 1e-3 || dcI <= 0 || dcR <= 0) return -1;
  return (float)((acR / dcR) / (acI / dcI));
}

// =====================================================================
//  LỊCH SỬ ĐO – lưu trong flash ESP32: mỗi ngày 1 file /h/YYYY-MM-DD.bin
//  Mỗi bản ghi 7 byte: thời điểm (giây, epoch) + BPM + SpO2×10, ghi 2 giây/lần khi đo hợp lệ
// =====================================================================
const int      HIST_KEEP_DAYS  = 30;          // giữ tối đa 30 ngày
const size_t   HIST_MIN_FREE   = 150 * 1024;  // còn ít hơn 150 KB trống thì xóa ngày cũ nhất
const uint32_t HIST_STEP_MS    = 2000;
const int      HIST_BUF_N      = 10;          // gom 10 bản ghi (20 s) rồi mới ghi flash
const int      HIST_CHUNK_RECS = 300;         // gửi lịch sử: 300 bản ghi / gói

struct __attribute__((packed)) HistRec { uint32_t t; uint8_t bpm; uint16_t sp10; };
HistRec  histBuf[HIST_BUF_N];
int      histN = 0;
uint32_t lastHistMs = 0;
bool     fsOk = false, ntpStarted = false;

bool clockValid() { return time(nullptr) > 1700000000; }       // đã có giờ thật chưa
String dayKeyOf(time_t t) {
  struct tm tmv; localtime_r(&t, &tmv);
  char b[12]; strftime(b, sizeof(b), "%Y-%m-%d", &tmv);
  return String(b);
}
String dayPath(const String& d) { return "/h/" + d + ".bin"; }

// Danh sách các ngày có dữ liệu (tăng dần), tối đa 'maxN' ngày gần nhất
String histDays(int maxN) {
  if (!fsOk) return "";
  String names[HIST_KEEP_DAYS + 8]; int n = 0;
  File dir = LittleFS.open("/h");
  if (!dir) return "";
  for (File f = dir.openNextFile(); f && n < HIST_KEEP_DAYS + 8; f = dir.openNextFile()) {
    String nm = f.name(); int sl = nm.lastIndexOf('/'); if (sl >= 0) nm = nm.substring(sl + 1);
    if (nm.endsWith(".bin")) names[n++] = nm.substring(0, nm.length() - 4);
  }
  for (int i = 1; i < n; i++) { String k = names[i]; int j = i - 1; while (j >= 0 && names[j] > k) { names[j + 1] = names[j]; j--; } names[j + 1] = k; }
  String out;
  for (int i = max(0, n - maxN); i < n; i++) { if (out.length()) out += ","; out += names[i]; }
  return out;
}

// Xóa ngày cũ nhất khi quá 30 ngày hoặc flash sắp đầy
void histCleanup() {
  for (int guard = 0; guard < 40; guard++) {
    String all = histDays(1000);
    int count = all.length() ? 1 : 0;
    for (char ch : all) if (ch == ',') count++;
    bool lowSpace = LittleFS.totalBytes() - LittleFS.usedBytes() < HIST_MIN_FREE;
    if (count == 0 || (count <= HIST_KEEP_DAYS && !lowSpace)) return;
    String oldest = all.substring(0, all.indexOf(',') < 0 ? all.length() : all.indexOf(','));
    if (oldest == dayKeyOf(time(nullptr))) return;            // không xóa ngày hôm nay
    LittleFS.remove(dayPath(oldest));
    Serial.println("Xoa lich su cu: " + oldest);
  }
}

void histFlush() {
  if (!fsOk || histN == 0) return;
  String curDay; File f;
  for (int i = 0; i < histN; i++) {
    String d = dayKeyOf(histBuf[i].t);
    if (d != curDay) {
      if (f) f.close();
      bool isNew = !LittleFS.exists(dayPath(d));
      if (isNew) histCleanup();
      f = LittleFS.open(dayPath(d), FILE_APPEND);
      curDay = d;
      if (isNew) publishConfig();                             // báo web có thêm ngày mới
    }
    if (f) f.write((const uint8_t*)&histBuf[i], sizeof(HistRec));
  }
  if (f) f.close();
  histN = 0;
}

// Gọi mỗi giây
void histTick() {
  int b = bpmOut();
  if (fingerPresent && b > 0 && haveValidSpO2 && clockValid() && millis() - lastHistMs >= HIST_STEP_MS) {
    lastHistMs = millis();
    histBuf[histN++] = { (uint32_t)time(nullptr), (uint8_t)b, (uint16_t)(spo2Display * 10) };
    if (histN >= HIST_BUF_N) histFlush();
  }
  if (!fingerPresent && histN) histFlush();                    // bỏ tay -> ghi ngay
}

// ---- Gửi lịch sử 1 ngày cho web theo từng gói (không làm nghẽn việc đo) ----
struct HistJob { bool active = false; File f; String day, q; uint32_t size = 0, off = 0; uint8_t via = 0, num = 0; } job;

void histSendText(const char* txt, size_t len) {
  if (job.via == 0) ws.sendTXT(job.num, txt, len);
  else if (mqtt.connected()) mqtt.publish(T_HIST.c_str(), txt);
}

void histStart(const String& day, const String& q, uint8_t via, uint8_t num) {
  histFlush();
  if (job.f) job.f.close();
  job.active = true; job.day = day; job.q = q; job.via = via; job.num = num; job.off = 0; job.size = 0;
  if (fsOk && LittleFS.exists(dayPath(day))) { job.f = LittleFS.open(dayPath(day), FILE_READ); job.size = job.f.size(); }
}

void histStep() {
  static uint32_t lastStep = 0;
  if (!job.active || millis() - lastStep < 15) return;
  lastStep = millis();
  static uint8_t raw[HIST_CHUNK_RECS * sizeof(HistRec)];
  static unsigned char b64[HIST_CHUNK_RECS * sizeof(HistRec) * 4 / 3 + 8];
  static char msg[HIST_CHUNK_RECS * sizeof(HistRec) * 4 / 3 + 200];
  size_t n = job.f ? job.f.read(raw, sizeof(raw)) : 0;
  size_t olen = 0;
  if (n) mbedtls_base64_encode(b64, sizeof(b64), &olen, raw, n);
  b64[olen] = 0;
  int len = snprintf(msg, sizeof(msg), "{\"t\":\"h\",\"q\":\"%s\",\"d\":\"%s\",\"o\":%lu,\"n\":%lu,\"b\":\"%s\"}",
                     job.q.c_str(), job.day.c_str(), (unsigned long)job.off, (unsigned long)job.size, (const char*)b64);
  histSendText(msg, len);
  job.off += n;
  if (n == 0 || job.off >= job.size) { if (job.f) job.f.close(); job.active = false; }
}

// =====================================================================
//  CẤU HÌNH + LỆNH TỪ WEB
// =====================================================================
void loadConfig() {
  prefs.begin("hm", true);
  // Hệ số SpO2 = a·R + b luôn lấy từ config.h (sửa config.h rồi nạp lại là có hiệu lực ngay,
  // không bị giá trị cũ đã lưu trong flash đè lên)
  cfg.a        = DEF_COEF_A;
  cfg.b        = DEF_COEF_B;
  cfg.bpmLo    = prefs.getInt("bpmLo", DEF_BPM_LOW);
  cfg.bpmHi    = prefs.getInt("bpmHi", DEF_BPM_HIGH);
  cfg.spo2Lo   = prefs.getInt("spo2Lo", DEF_SPO2_LOW);
  cfg.buzz     = prefs.getBool("buzz", true);
  cfg.beatBeep = prefs.getBool("beep", false);
  prefs.end();
}

void saveConfig() {
  prefs.begin("hm", false);
  prefs.putFloat("a", cfg.a);        prefs.putFloat("b", cfg.b);
  prefs.putInt("bpmLo", cfg.bpmLo);  prefs.putInt("bpmHi", cfg.bpmHi);
  prefs.putInt("spo2Lo", cfg.spo2Lo);
  prefs.putBool("buzz", cfg.buzz);   prefs.putBool("beep", cfg.beatBeep);
  prefs.end();
}

int cfgJson(char* buf, size_t n) {
  String sta = WiFi.status() == WL_CONNECTED ? WiFi.localIP().toString() : "";
  return snprintf(buf, n,
    "{\"t\":\"cfg\",\"a\":%.4f,\"b\":%.4f,\"bpmLo\":%d,\"bpmHi\":%d,\"spo2Lo\":%d,"
    "\"buzz\":%d,\"beep\":%d,\"id\":\"%s\",\"ap\":\"%s\",\"sta\":\"%s\",\"ssid\":\"%s\",\"mq\":%d,\"sen\":%d,"
    "\"fs\":%d,\"clk\":%d,\"days\":\"%s\"}",
    cfg.a, cfg.b, cfg.bpmLo, cfg.bpmHi, cfg.spo2Lo, cfg.buzz, cfg.beatBeep, DEVICE_ID,
    WiFi.softAPIP().toString().c_str(), sta.c_str(),
    WiFi.status() == WL_CONNECTED ? WiFi.SSID().c_str() : "", mqtt.connected(), sensorOk,
    fsOk, clockValid(), histDays(14).c_str());
}

void publishConfig() {
  char buf[700];
  int len = cfgJson(buf, sizeof(buf));
  ws.broadcastTXT(buf, len);
  if (mqtt.connected()) mqtt.publish(T_CFG.c_str(), buf, true);
}

bool jsonNum(const String& m, const char* key, float& out) {
  String k = String("\"") + key + "\"";
  int i = m.indexOf(k);
  if (i < 0) return false;
  i = m.indexOf(':', i + k.length());
  if (i < 0) return false;
  out = m.substring(i + 1).toFloat();
  return true;
}

String jsonStr(const String& m, const char* key) {
  String k = String("\"") + key + "\"";
  int i = m.indexOf(k);
  if (i < 0) return "";
  i = m.indexOf('"', m.indexOf(':', i + k.length()) + 1);
  int j = m.indexOf('"', i + 1);
  return (i < 0 || j < 0) ? "" : m.substring(i + 1, j);
}

// via: 0 = WebSocket (local, client 'num'), 1 = MQTT (server)
void handleCommand(const uint8_t* payload, size_t len, uint8_t via, uint8_t num) {
  String m;
  m.reserve(len);
  for (size_t i = 0; i < len; i++) m += (char)payload[i];
  String cmd = jsonStr(m, "cmd");
  Serial.println("[CMD] " + m);
  if (cmd == "cfg") {
    float v;
    if (jsonNum(m, "a", v))      cfg.a = v;
    if (jsonNum(m, "b", v))      cfg.b = v;
    if (jsonNum(m, "bpmLo", v))  cfg.bpmLo  = constrain((int)v, 20, 200);
    if (jsonNum(m, "bpmHi", v))  cfg.bpmHi  = constrain((int)v, 40, 250);
    if (jsonNum(m, "spo2Lo", v)) cfg.spo2Lo = constrain((int)v, 50, 100);
    if (jsonNum(m, "buzz", v))   cfg.buzz = v > 0.5f;
    if (jsonNum(m, "beep", v))   cfg.beatBeep = v > 0.5f;
    if (cfg.bpmLo >= cfg.bpmHi) cfg.bpmHi = cfg.bpmLo + 10;
    saveConfig();
    publishConfig();
  } else if (cmd == "mute")   { mutedUntil = millis() + 60000; }
  else if (cmd == "unmute")   { mutedUntil = millis(); }
  else if (cmd == "test")     { beepUntil = millis() + 800; }
  else if (cmd == "get")      { publishConfig(); }
  else if (cmd == "time") {                       // web gửi giờ hiện tại (dùng khi chưa có Internet)
    long t = 0;
    int i = m.indexOf("\"t\":");
    if (i >= 0) t = m.substring(i + 4).toInt();
    if (!clockValid() && t > 1700000000) {
      struct timeval tv = { (time_t)t, 0 };
      settimeofday(&tv, nullptr);
      Serial.println("Da dat gio tu trinh duyet: " + dayKeyOf(time(nullptr)));
      publishConfig();
    }
  }
  else if (cmd == "hist")     { histStart(jsonStr(m, "d"), jsonStr(m, "q"), via, num); }
  else if (cmd == "histdel")  {
    String d = jsonStr(m, "d");
    histFlush();
    if (fsOk && d.length() == 10) LittleFS.remove(dayPath(d));
    publishConfig();
  }
}

void onWsEvent(uint8_t num, WStype_t type, uint8_t* payload, size_t len) {
  if (type == WStype_CONNECTED) {
    char buf[700];
    int n = cfgJson(buf, sizeof(buf));
    ws.sendTXT(num, buf, n);
  } else if (type == WStype_TEXT) {
    handleCommand(payload, len, 0, num);
  }
}

void onMqttMessage(char* topic, byte* payload, unsigned int len) { handleCommand(payload, len, 1, 0); }

// ---------------- Gửi 1 gói dữ liệu lên web ----------------
// Gói qua server trung gian (Internet) gom nhiều mẫu hơn -> ít gói hơn, không làm nghẽn vòng lặp
const int MQTT_BATCH = BATCH * MQTT_DATA_EVERY;
uint32_t  mIr[MQTT_BATCH], mRed[MQTT_BATCH];
int       nM = 0;

int buildData(char* msg, int size, const uint32_t* ir, const uint32_t* red, int n) {
  bool muted = (int32_t)(mutedUntil - millis()) > 0;
  int p = snprintf(msg, size, "{\"t\":\"d\",\"ir\":[");
  for (int i = 0; i < n; i++) p += snprintf(msg + p, size - p, "%s%lu", i ? "," : "", (unsigned long)ir[i]);
  p += snprintf(msg + p, size - p, "],\"red\":[");
  for (int i = 0; i < n; i++) p += snprintf(msg + p, size - p, "%s%lu", i ? "," : "", (unsigned long)red[i]);
  p += snprintf(msg + p, size - p,
                "],\"bpm\":%d,\"spo2\":%.0f,\"sl\":%.1f,\"r\":%.3f,\"f\":%d,\"al\":%d,\"why\":%d,\"mu\":%d}",
                bpmOut(), spo2Out(), spo2Lin, rNow, fingerPresent, alarmOn, alarmWhy, muted);
  return p;
}

void sendData() {
  // 1) Web mạng local (WebSocket): gửi ngay 10 mẫu/gói = 10 gói/giây -> sóng mượt, trễ thấp
  if (ws.connectedClients() > 0) {
    char msg[460];
    int p = buildData(msg, sizeof(msg), irB, redB, BATCH);
    ws.broadcastTXT(msg, p);
  }
#if USE_MQTT
  // 2) Server trung gian: gom MQTT_DATA_EVERY gói rồi mới gửi 1 lần
  if (!mqtt.connected()) { nM = 0; return; }
  for (int i = 0; i < BATCH; i++) { mIr[nM] = irB[i]; mRed[nM] = redB[i]; nM++; }
  if (nM >= MQTT_BATCH) {
    static char big[MQTT_BATCH * 16 + 160];
    buildData(big, sizeof(big), mIr, mRed, nM);
    mqtt.publish(T_DATA.c_str(), big);
    nM = 0;
  }
#endif
}

// ---------------- Mỗi giây: BPM hiển thị, R, SpO2 hồi quy, báo động ----------------
void everySecond() {
  // Số BPM hiển thị:
  //  - BPM_SETTLE_S giây đầu: chạy theo giá trị đo (đang ổn định)
  //  - Sau đó KHÓA: giữ nguyên, không nhích ±1 theo dao động tự nhiên giữa các nhịp.
  //    Chỉ đổi khi giá trị đo lệch >= BPM_HOLD_BAND liên tục BPM_HOLD_S giây (nhịp tim thật sự thay đổi)
  if (!haveValidBPM) {
    beatShown = 0;
  } else if (!bpmLocked) {
    beatShown = beatAvg;
    if (bpmSettleLeft > 0) bpmSettleLeft--;
    if (bpmSettleLeft == 0 && validRateCount >= 4) {         // cần ít nhất 4 nhịp mới khóa
      bpmLocked = true; bpmDiffSec = 0;
      Serial.printf("BPM on dinh, khoa hien thi: %d\n", beatShown);
    }
  } else if (abs(beatAvg - beatShown) >= BPM_HOLD_BAND) {
    if (++bpmDiffSec >= BPM_HOLD_S) { beatShown = beatAvg; bpmDiffSec = 0; }
  } else {
    bpmDiffSec = 0;
  }

  // Tỉ số R + SpO2 theo hồi quy tuyến tính (tham khảo)
  rNow = fingerPresent ? computeR() : -1;
  spo2Lin = (rNow > 0.2f && rNow < 2.0f) ? constrain(cfg.a * rNow + cfg.b, 0.0f, 100.0f) : -1;   // SpO2 = a·R + b
#if SPO2_MODE == 1
  // SpO2 hiển thị = a·R + b (trung bình 5 giây, bỏ giá trị nhảy > 4 % – dùng chung bộ lọc với Maxim)
  if (spo2Lin > 0) addValidSpO2((int)(spo2Lin + 0.5f));
#endif

  // Báo động: dùng BPM + SpO2 (Maxim) đang hiển thị
  int b = bpmOut(); float s = spo2Out();
  uint8_t why = 0;
  if (fingerPresent) {
    if (b > 0 && b < cfg.bpmLo)            why |= 1;
    if (b > 0 && b > cfg.bpmHi)            why |= 2;
    if (s >= 0 && s < cfg.spo2Lo)          why |= 4;
  }
  if (why) {
    okCnt = 0;
    if (++overCnt >= ALARM_HOLD_S) {
      if (!alarmOn) Serial.printf("!!! BAO DONG (ma %d): BPM=%d SpO2=%.0f\n", why, b, s);
      alarmOn = true; alarmWhy = why;
    }
  } else {
    overCnt = 0;
    if (alarmOn && ++okCnt >= ALARM_HOLD_S) { alarmOn = false; alarmWhy = 0; mutedUntil = 0; }
  }

  histTick();                                    // ghi lịch sử đo

  Serial.printf("IR=%lu, Red=%lu, BPM=%d (avg %d), SpO2=%.0f, R=%.3f, SpO2_hoiquy=%.1f, SpO2_Maxim=%d%s\n",
                (unsigned long)lastIR, (unsigned long)lastRed, b, beatAvg, s, rNow, spo2Lin,
                validSpO2 == 1 ? (int)rawSpO2 : -1, alarmOn ? "  [CANH BAO]" : "");
}

// ---------------- Còi ----------------
void updateBuzzer() {
  uint32_t now = millis();
  if (beatFlag) {
    beatFlag = false;
    if (cfg.beatBeep && cfg.buzz && !alarmOn) beepUntil = now + 40;
  }
  // Bíp 1 lần khi đã có đủ BPM + SpO2 hợp lệ (theo code của nhóm)
  if (fingerPresent && bpmOut() > 0 && haveValidSpO2 && !measurementBeeped) {
    measurementBeeped = true;
    startBeep();
    Serial.println("Measurement values ready: beep.");
  }
  bool muted = (int32_t)(mutedUntil - now) > 0;
  bool on = (int32_t)(beepUntil - now) > 0;
  if (alarmOn && cfg.buzz && !muted) on = (now / 250) % 2 == 0;   // báo động: kêu ngắt quãng
  digitalWrite(PIN_BUZZER, (on == (bool)BUZZER_ACTIVE_HIGH) ? HIGH : LOW);
}

// =====================================================================
//  WiFi: ưu tiên WiFi local; chỉ dò WiFi Internet khi không có máy nào kết nối vào ESP32
// =====================================================================
const int N_WIFI = sizeof(WIFI_LIST) / sizeof(WIFI_LIST[0]);
int       staIdx = -1;
uint32_t  staTry = 0, staIdleSince = 0;
bool      staUp = false, staTrying = false;

bool wifiConfigured(int i) {
  const char* s = WIFI_LIST[i].ssid;
  return s && s[0] && strncmp(s, "TEN_WIFI", 8) != 0 && strncmp(s, "HOTSPOT_DIEN_THOAI", 18) != 0;
}
bool anyWifiConfigured() {
  for (int i = 0; i < N_WIFI; i++) if (wifiConfigured(i)) return true;
  return false;
}

void tryNextWifi() {
  for (int k = 0; k < N_WIFI; k++) {
    staIdx = (staIdx + 1) % N_WIFI;
    if (!wifiConfigured(staIdx)) continue;
    Serial.printf("Thu ket noi WiFi Internet: %s\n", WIFI_LIST[staIdx].ssid);
    WiFi.begin(WIFI_LIST[staIdx].ssid, WIFI_LIST[staIdx].pass);
    staTry = millis();
    staTrying = true;
    return;
  }
}

void stopTrying(const char* why) {
  WiFi.disconnect(false);
  staTrying = false;
  staIdleSince = millis();
  Serial.println(why);
}

void wifiLoop() {
  if (WiFi.status() == WL_CONNECTED) {
    staTrying = false;
    if (!staUp) {
      staUp = true;
      Serial.printf("Da co Internet qua '%s'. IP trong mang nay: http://%s\n",
                    WiFi.SSID().c_str(), WiFi.localIP().toString().c_str());
      if (!ntpStarted) { configTzTime("ICT-7", "pool.ntp.org", "time.google.com"); ntpStarted = true; }   // lấy giờ chuẩn
      publishConfig();
    }
    return;
  }
  if (staUp) { staUp = false; staIdleSince = millis(); Serial.println("Mat WiFi Internet -> van chay mang local"); publishConfig(); }
  if (!anyWifiConfigured()) return;
  bool localInUse = WiFi.softAPgetStationNum() > 0;
  if (staTrying && localInUse)                 { stopTrying("Co thiet bi vao WiFi local -> tam dung tim WiFi Internet"); return; }
  if (staTrying && millis() - staTry > 10000)  { stopTrying("Khong vao duoc WiFi Internet, se thu lai sau"); return; }
  if (!staTrying && !localInUse && millis() - staIdleSince > 20000) tryNextWifi();
}

// ---------------- MQTT (server trung gian) ----------------
uint32_t lastMqttTry = 0;
bool     mqttWasUp   = false;

uint32_t mqttWait    = 10000;   // thời gian chờ giữa 2 lần thử, tăng dần khi lỗi (tối đa 2 phút)

void mqttLoop() {
#if USE_MQTT
  if (WiFi.status() != WL_CONNECTED) return;
  if (mqtt.connected()) { mqtt.loop(); return; }
  if (mqttWasUp) { mqttWasUp = false; mqttWait = 10000; Serial.println("Mat ket noi MQTT"); }
  // Mỗi lần thử kết nối làm ESP32 "đứng" vài giây -> không thử dồn dập, nhất là khi web local đang xem
  uint32_t wait = mqttWait;
  if (ws.connectedClients() > 0 && wait < 60000) wait = 60000;
  if (lastMqttTry && millis() - lastMqttTry < wait) return;
  lastMqttTry = millis();
  String clientId = String(DEVICE_ID) + "-" + String((uint32_t)ESP.getEfuseMac(), HEX);
  Serial.printf("Ket noi MQTT %s ... ", MQTT_HOST);
  if (mqtt.connect(clientId.c_str(), T_STATUS.c_str(), 0, true, "offline")) {
    Serial.println("OK");
    mqttWasUp = true;
    mqtt.subscribe(T_CMD.c_str());
    mqtt.publish(T_STATUS.c_str(), "online", true);
    publishConfig();
    mqttWait = 10000;
  } else {
    mqttWait = min<uint32_t>(mqttWait * 2, 120000);
    Serial.printf("loi %d, thu lai sau %lu s\n", mqtt.state(), (unsigned long)(mqttWait / 1000));
  }
#endif
}

// =====================================================================
void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUZZER, OUTPUT);
  digitalWrite(PIN_BUZZER, BUZZER_ACTIVE_HIGH ? LOW : HIGH);
  pinMode(PIN_POWER_LED, OUTPUT);
  digitalWrite(PIN_POWER_LED, HIGH);             // LED nguồn sáng
  loadConfig();

  String base = String("utc-heart/") + DEVICE_ID + "/";
  T_DATA = base + "data"; T_CFG = base + "cfg"; T_CMD = base + "cmd"; T_STATUS = base + "status"; T_HIST = base + "hist";

  // Giờ Việt Nam (UTC+7) + bộ nhớ lưu lịch sử
  setenv("TZ", "ICT-7", 1); tzset();
  fsOk = LittleFS.begin(true);                   // lần đầu sẽ tự format
  if (fsOk) {
    if (!LittleFS.exists("/h")) LittleFS.mkdir("/h");
    Serial.printf("LittleFS OK: da dung %u / %u KB\n", (unsigned)(LittleFS.usedBytes() / 1024), (unsigned)(LittleFS.totalBytes() / 1024));
  } else Serial.println("LittleFS loi -> khong luu duoc lich su (kiem tra Partition Scheme co SPIFFS)");

  Wire.begin(PIN_SDA, PIN_SCL);
  oledBegin();

  sensorOk = particleSensor.begin(Wire, I2C_SPEED_FAST);
  if (sensorOk) {
    // (LED brightness, sample average, LED mode, sample rate, pulse width, ADC range) – giống code của nhóm
    particleSensor.setup(0x1F, 4, 2, 400, 411, 4096);   // 400 Hz / 4 = 100 mẫu/s, Red + IR
    particleSensor.clearFIFO();
    particleSensor.setPulseAmplitudeRed(0x1F);
    particleSensor.setPulseAmplitudeIR(0x1F);
    particleSensor.setPulseAmplitudeGreen(0);
    Serial.println("MAX30102 OK");
  } else {
    Serial.println("ERROR: MAX30102 not found. Check power, SDA and SCL.");
  }

  // WiFi: vừa phát WiFi local (AP) vừa kết nối WiFi có Internet (STA)
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP(AP_SSID, AP_PASS);
  WiFi.setAutoReconnect(false);
  WiFi.setSleep(false);                          // giảm trễ khi lấy mẫu (theo code của nhóm)
  Serial.printf("\nWiFi local: %s (mat khau %s) -> http://%s\n",
                AP_SSID, AP_PASS, WiFi.softAPIP().toString().c_str());
  if (anyWifiConfigured()) tryNextWifi();
  else Serial.println("Chua khai bao WiFi Internet trong config.h -> chi chay mang local");
  if (MDNS.begin("heartmonitor")) MDNS.addService("http", "tcp", 80);

  server.on("/", []() { server.send_P(200, "text/html", index_html); });
  server.onNotFound([]() { server.sendHeader("Location", "/"); server.send(302, "text/plain", ""); });
  server.begin();
  ws.begin();
  ws.onEvent(onWsEvent);

  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setBufferSize(4096);                      // đủ cho gói lịch sử
  mqtt.setKeepAlive(20);
  mqtt.setSocketTimeout(3);
  mqtt.setCallback(onMqttMessage);

  Serial.printf("Ma thiet bi (nhap tren web khi dung qua server): %s\n", DEVICE_ID);
  Serial.println("Place your finger steadily over the sensor.");
}

uint32_t lastTick = 0;

void loop() {
  // Đọc TẤT CẢ mẫu mới trong FIFO, mỗi mẫu xử lý đúng 1 lần
  if (sensorOk) {
    particleSensor.check();
    while (particleSensor.available()) {
      uint32_t red = particleSensor.getFIFORed();
      uint32_t ir  = particleSensor.getFIFOIR();
      particleSensor.nextSample();
      processSample(ir, red);
      irB[nB] = ir; redB[nB] = red;            // gom mẫu thô gửi lên web
      if (++nB >= BATCH) { sendData(); nB = 0; }
    }
  }

  if (millis() - lastTick >= 1000) { lastTick = millis(); everySecond(); }

  updateBuzzer();
  oledLoop();
  histStep();                                    // gửi lịch sử theo từng gói nếu web yêu cầu

  server.handleClient();
  ws.loop();
  wifiLoop();
  mqttLoop();
}
