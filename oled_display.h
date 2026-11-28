#pragma once
// =====================================================================
//  MÀN HÌNH OLED – giao diện theo code của nhóm:
//   - Chưa đặt tay: "Please place your finger and wait..." + địa chỉ web
//   - Đang đo: dòng trên "BPM:xx  SpO2:xx%" + chấm nháy theo nhịp, sóng PPG phía dưới
//   - Báo động: dòng trên nhấp nháy "! CANH BAO ..."
//  Nối chung I2C với MAX30102: SDA -> GPIO21, SCL -> GPIO22
//  Chọn loại màn trong config.h (USE_OLED, OLED_SH1106, OLED_HEIGHT, OLED_ADDR)
// =====================================================================

extern bool staUp;           // khai báo trong HeartMonitor.ino

#include "ppg_filter.h"   // bộ lọc sóng PPG (trung vị + thông dải 0.5–4 Hz)

#if USE_OLED

#include <Adafruit_GFX.h>
#if OLED_SH1106
  #include <Adafruit_SH110X.h>
  Adafruit_SH1106G display(128, OLED_HEIGHT, &Wire, -1, 400000, 400000);
  #define OLED_ON  SH110X_WHITE
  #define OLED_OFF SH110X_BLACK
#else
  #include <Adafruit_SSD1306.h>
  Adafruit_SSD1306 display(128, OLED_HEIGHT, &Wire, -1, 400000, 400000);
  #define OLED_ON  SSD1306_WHITE
  #define OLED_OFF SSD1306_BLACK
#endif

bool oledOk = false;

// ---- Sóng PPG: mỗi điểm = trung bình 4 mẫu đã lọc (25 điểm/giây) -> 128 điểm ~ 5 giây ----
const int WAVE_W = 128;
float wave[WAVE_W] = {0};
int   wavePos = 0, waveCount = 0;     // wavePos: vị trí ghi tiếp theo (cũng là điểm cũ nhất)
float waveAcc = 0, waveLo = 0, waveHi = 0;
byte  waveN = 0;
int   waveSkip = 0;                   // bỏ 1 giây đầu (bộ lọc đang ổn định)
unsigned long beatFlashMs = 0, lastDisplayUpdate = 0;
PpgFilter oledFilter;                 // lọc trung vị + thông dải 0.5–4 Hz (ppg_filter.h)

void oledResetWave() {
  wavePos = 0; waveCount = 0;
  waveAcc = 0; waveN = 0; waveLo = waveHi = 0; waveSkip = 0;
  oledFilter.reset();
  for (int i = 0; i < WAVE_W; i++) wave[i] = 0;
}

// Gọi mỗi mẫu IR (100 Hz) khi có ngón tay
void oledSample(uint32_t ir) {
  float v = oledFilter.step((float)ir);
  if (waveSkip < 100) { waveSkip++; return; }
  waveAcc += v;
  if (++waveN >= DOWNSAMPLE) {
    wave[wavePos] = waveAcc / DOWNSAMPLE;
    wavePos = (wavePos + 1) % WAVE_W;
    if (waveCount < WAVE_W) waveCount++;
    waveAcc = 0; waveN = 0;
  }
}

void oledBeat() { beatFlashMs = millis(); }

void drawWave(int top, int bottom) {
  if (waveCount < 2) return;
  int start = WAVE_W - waveCount;          // chưa đủ điểm thì vẽ dồn về bên phải
  float mn = 1e9f, mx = -1e9f;
  for (int x = start; x < WAVE_W; x++) {
    float v = wave[(wavePos + x) % WAVE_W];
    if (v < mn) mn = v;
    if (v > mx) mx = v;
  }
  // Thang đo co giãn từ từ (mở rộng nhanh, thu hẹp chậm) -> sóng không bị "nhảy" biên độ
  if (waveLo == 0 && waveHi == 0) { waveLo = mn; waveHi = mx; }
  waveLo = (mn < waveLo) ? mn : waveLo + 0.05f * (mn - waveLo);
  waveHi = (mx > waveHi) ? mx : waveHi + 0.05f * (mx - waveHi);
  float lo = waveLo, hi = waveHi;
  if (hi - lo < 30.0f) {                   // khóa biên độ tối thiểu để nhiễu nhỏ không bị phóng đại
    float mid = (hi + lo) * 0.5f;
    hi = mid + 15.0f; lo = mid - 15.0f;
  }
  const int h = bottom - top;
  int prevY = -1;
  for (int x = start; x < WAVE_W; x++) {
    float v = wave[(wavePos + x) % WAVE_W];
    int y = bottom - (int)((v - lo) / (hi - lo) * h);
    if (y < top) y = top;
    if (y > bottom) y = bottom;
    if (prevY >= 0) display.drawLine(x - 1, prevY, x, y, OLED_ON);
    else display.drawPixel(x, y, OLED_ON);
    prevY = y;
  }
}

void showPlaceFinger() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(OLED_ON);
  if (!sensorOk) {
    display.setCursor(0, 7);  display.print("ERROR: MAX30102");
    display.setCursor(0, 19); display.print("not found.");
    display.setCursor(0, 31); display.print("Check SDA/SCL/VCC");
  } else {
    display.setCursor(24, 3);  display.print("Please place");
    display.setCursor(24, 13); display.print("your finger");
    display.setCursor(24, 23); display.print("and wait...");
  }
#if OLED_HEIGHT >= 64
  display.drawFastHLine(0, 35, 128, OLED_ON);
  display.setCursor(0, 39); display.print("Web: 192.168.4.1");
  display.setCursor(0, 48);
  if (staUp) { display.print("LAN: "); display.print(WiFi.localIP()); }
  else       { display.print("WiFi:"); display.print(AP_SSID); }
  display.setCursor(0, 57);
  display.print("Server: "); display.print(mqtt.connected() ? "OK" : "--");
#endif
  display.display();
}

void updateOLED() {
  display.clearDisplay();
  display.setTextColor(OLED_ON);
  display.setTextSize(1);

  if (alarmOn && (millis() / 400) % 2 == 0) {
    // Báo động: dòng trên nhấp nháy nền sáng chữ tối
    display.fillRect(0, 0, 128, 9, OLED_ON);
    display.setTextColor(OLED_OFF);
    display.setCursor(1, 1);
    display.print("!CANH BAO:");
    if (alarmWhy & 1) display.print("NHIP THAP");
    else if (alarmWhy & 2) display.print("NHIP CAO");
    else if (alarmWhy & 4) display.print("SpO2 THAP");
    display.setTextColor(OLED_ON);
  } else {
    int b = bpmOut(); float s = spo2Out();
    display.setCursor(0, 0);
    display.print("BPM:");
    if (b > 0) display.print(b); else display.print("--");
    display.setCursor(54, 0);
    display.print("SpO2:");
    if (s >= 0) { display.print((int)s); display.print("%"); } else display.print("--");
    // Chấm nháy mỗi khi bắt được một nhịp
    if (millis() - beatFlashMs < 150) display.fillCircle(122, 4, 4, OLED_ON);
  }
#if OLED_HEIGHT >= 64
  drawWave(16, 63);
#else
  drawWave(11, 31);
#endif
  display.display();
}

void oledBegin() {
#if OLED_SH1106
  oledOk = display.begin(OLED_ADDR, true);
#else
  oledOk = display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR);
#endif
  if (!oledOk) { Serial.println("ERROR: OLED not found. Check SDA/SCL/address."); return; }
  Serial.println("OLED OK");
  display.clearDisplay();
  display.setTextColor(OLED_ON);
  display.setTextSize(1);
  display.setCursor(0, 0);  display.print("Health Monitor");
  display.setCursor(0, 12); display.print("with MAX30102");
  display.setCursor(0, 24); display.print("UTC - Dien tu y sinh");
  display.display();
}

// Gọi trong loop(): đang đo thì vẽ lại mỗi 70 ms, chưa đặt tay thì vẽ màn hình chờ mỗi 500 ms
void oledLoop() {
  if (!oledOk) return;
  unsigned long interval = fingerPresent ? 70 : 500;
  if (millis() - lastDisplayUpdate < interval) return;
  lastDisplayUpdate = millis();
  if (fingerPresent) updateOLED();
  else showPlaceFinger();
}

#else   // USE_OLED = 0
void oledBegin() {}
void oledLoop() {}
void oledSample(uint32_t) {}
void oledBeat() {}
void oledResetWave() {}
#endif
