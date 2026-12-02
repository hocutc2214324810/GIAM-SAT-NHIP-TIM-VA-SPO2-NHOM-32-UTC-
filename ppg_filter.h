#pragma once
// =====================================================================
//  BỘ LỌC SÓNG PPG (chỉ dùng để HIỂN THỊ sóng trên OLED; web có bộ lọc y hệt)
//  Mẫu vào: 100 Hz (IR hoặc Red thô từ MAX30102)
//   1) Lọc trung vị 5 mẫu   -> bỏ gai nhọn do rung tay / nhiễu I2C
//   2) Thông cao Butterworth bậc 2, fc = 0.5 Hz  -> bỏ thành phần DC + trôi nền do thở
//   3) Thông thấp Butterworth bậc 4, fc = 4 Hz   -> bỏ nhiễu cao tần, nhiễu điện lưới 50 Hz
//  => Dải thông 0.5–4 Hz = 30–240 BPM: giữ trọn dạng sóng mạch (đỉnh tâm thu + khấc dicrotic)
//  Thuật toán đo BPM / SpO2 KHÔNG dùng bộ lọc này (vẫn chạy trên tín hiệu gốc như code của nhóm).
// =====================================================================
#include <math.h>
#include <stdint.h>

// ---- 1 khâu bậc 2 (biquad, dạng Direct Form II transposed) ----
struct Biquad {
  float b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0;
  float s1 = 0, s2 = 0;

  // Thiết kế theo công thức RBJ (Audio EQ Cookbook)
  void design(bool highpass, float fc, float fs, float Q) {
    float w = 2.0f * (float)M_PI * fc / fs, c = cosf(w), al = sinf(w) / (2.0f * Q);
    float a0 = 1.0f + al;
    if (highpass) { b0 = (1 + c) / 2; b1 = -(1 + c); b2 = (1 + c) / 2; }
    else          { b0 = (1 - c) / 2; b1 =  (1 - c);  b2 = (1 - c) / 2; }
    b0 /= a0; b1 /= a0; b2 /= a0;
    a1 = -2.0f * c / a0; a2 = (1.0f - al) / a0;
  }
  // Đặt trạng thái như thể đầu vào đã đứng yên ở giá trị u từ lâu (đầu ra = y) -> không bị giật lúc đầu
  void prime(float u, float y) { s2 = b2 * u - a2 * y; s1 = b1 * u - a1 * y + s2; }
  float step(float x) {
    float y = b0 * x + s1;
    s1 = b1 * x - a1 * y + s2;
    s2 = b2 * x - a2 * y;
    return y;
  }
};

struct PpgFilter {
  Biquad hp, lp1, lp2;
  float  med[5]; int medN = 0, medI = 0;
  bool   started = false;

  PpgFilter() { setup(100.0f); }
  void setup(float fs) {
    hp.design(true, 0.5f, fs, 0.7071f);    // thông cao bậc 2 (Butterworth: Q = 0.7071)
    lp1.design(false, 4.0f, fs, 0.5412f);  // thông thấp bậc 4 = 2 khâu bậc 2 Butterworth
    lp2.design(false, 4.0f, fs, 1.3066f);
    reset();
  }
  void reset() { started = false; medN = medI = 0; }

  float median5(float x) {
    med[medI] = x; medI = (medI + 1) % 5; if (medN < 5) medN++;
    float t[5]; for (int i = 0; i < medN; i++) t[i] = med[i];
    for (int i = 1; i < medN; i++) { float k = t[i]; int j = i - 1; while (j >= 0 && t[j] > k) { t[j + 1] = t[j]; j--; } t[j + 1] = k; }
    return t[medN / 2];
  }

  // Trả về sóng đã lọc (đơn vị: số đếm ADC, quanh 0). Dấu đã đảo: máu dồn tới -> sóng nhô LÊN
  float step(float raw) {
    float x = median5(raw);
    if (!started) { hp.prime(x, 0); lp1.s1 = lp1.s2 = lp2.s1 = lp2.s2 = 0; started = true; }
    return -lp2.step(lp1.step(hp.step(x)));
  }
};

// =====================================================================
//  PHÁT HIỆN NHỊP TIM trên sóng PPG đã lọc (thay cho checkForBeat của SparkFun)
//  Lý do thay: checkForBeat chỉ nhận nhịp khi biên độ AC trong khoảng 20–1000 số đếm.
//  Ngón tay đặt tốt, máu nhiều -> AC > 1000 -> checkForBeat KHÔNG báo nhịp -> BPM đứng "--".
//  Cách mới: tìm đỉnh tâm thu trên sóng đã lọc thông dải, với
//   - ngưỡng thích nghi = 50 % độ nhô trung bình của đỉnh (tự co giãn theo tín hiệu mạnh/yếu)
//   - thời gian trơ: >= 300 ms và >= 50 % chu kỳ trước -> không đếm nhầm đỉnh tâm trương
// =====================================================================
struct BeatDetector {
  PpgFilter f;
  float    y1 = 0, y2 = 0;        // 2 mẫu trước
  float    trough = 0;            // đáy thấp nhất kể từ đỉnh trước
  float    prom = 0;              // độ nhô trung bình của đỉnh (đỉnh - đáy trước nó)
  float    lMin = 0, lMax = 0;
  uint32_t n = 0, lastPeak = 0, lastInterval = 0;

  void reset() { f.reset(); y1 = y2 = 0; trough = 0; prom = 0; lMin = lMax = 0; n = 0; lastPeak = 0; lastInterval = 0; }

  // Gọi mỗi mẫu IR thô (100 Hz). Trả về true khi vừa qua 1 đỉnh tâm thu.
  bool step(float ir, float fs = 100.0f) {
    float y = f.step(ir);
    n++;
    if (n <= (uint32_t)fs) { y2 = y1; y1 = y; trough = y; return false; }      // 1 s đầu: bộ lọc ổn định
    if (n <= (uint32_t)(2 * fs)) {                                               // 1 s tiếp: học biên độ
      if (n == (uint32_t)fs + 1) lMin = lMax = y;
      if (y < lMin) lMin = y; if (y > lMax) lMax = y;
      y2 = y1; y1 = y; trough = y; return false;
    }
    if (prom <= 0) prom = (lMax - lMin) > 1e-3f ? (lMax - lMin) : 1;

    bool beat = false;
    uint32_t since = n - lastPeak;
    // Thời gian trơ: >= 0.30 s và >= 50 % chu kỳ trước, nhưng KHÔNG quá 0.45 s.
    // (Nếu không giới hạn: lỡ bỏ sót 1 nhịp -> chu kỳ trước bị gấp đôi -> thời gian trơ = đúng 1 chu kỳ thật
    //  -> nhịp thật nào cũng bị coi là "quá sớm" -> BPM kẹt ở 1/2 giá trị thật, vd 48 thay vì 95.)
    uint32_t refr  = (uint32_t)(0.30f * fs);
    if (lastInterval / 2 > refr) refr = lastInterval / 2;
    if (refr > (uint32_t)(0.45f * fs)) refr = (uint32_t)(0.45f * fs);
    if (y1 < trough) trough = y1;
    // Đỉnh = điểm cực đại cục bộ, nhô cao hơn đáy trước nó >= 50 % độ nhô trung bình
    // (dùng độ nhô thay cho biên độ tuyệt đối -> không bị ảnh hưởng khi nền trôi lên xuống theo nhịp thở)
    bool isPeak = (y1 > y2) && (y1 >= y) && (y1 - trough > 0.5f * prom);
    if (isPeak && (lastPeak == 0 || since > refr)) {
      prom = 0.75f * prom + 0.25f * (y1 - trough);
      if (lastPeak) lastInterval = since;
      lastPeak = n;
      trough = y1;
      beat = true;
    }
    // Lâu không thấy nhịp (2.5 s) -> hạ ngưỡng dần để bắt lại tín hiệu yếu hơn
    if (since > (uint32_t)(2.5f * fs)) prom *= 0.98f;
    y2 = y1; y1 = y;
    return beat;
  }
};
