#pragma once
// =====================================================================
//  CẤU HÌNH – các thông số nhóm cần sửa đều nằm trong file này
// =====================================================================

// ---------- 1. WiFi do ESP32 tự phát (chế độ mạng LOCAL) ----------
// Luôn bật. Mang đi đâu cũng dùng được: điện thoại kết nối vào WiFi này
// rồi mở http://192.168.4.1
#define AP_SSID   "UTC-HeartMonitor"
#define AP_PASS   "12345678"            // tối thiểu 8 ký tự

// ---------- 2. WiFi có Internet (để đẩy dữ liệu lên SERVER TRUNG GIAN) ----------
// ESP32 thử lần lượt các mạng dưới đây (WiFi nhà, phòng lab, hotspot điện thoại...).
// Không có mạng nào thì vẫn chạy bình thường ở chế độ local.
// Lưu ý: ESP32 chỉ bắt được WiFi 2.4 GHz.
struct WifiCred { const char* ssid; const char* pass; };
static const WifiCred WIFI_LIST[] = {
  { "BUI ANH TUAN",       "777777777" },          // WiFi nhà (lấy từ code ThingSpeak cũ)
  { "HOTSPOT_DIEN_THOAI", "MAT_KHAU_HOTSPOT"  },
};

// ---------- 3. Server trung gian (MQTT broker) ----------
// broker.emqx.io là broker công cộng miễn phí, không cần đăng ký.
// DEVICE_ID là "mã thiết bị": web phải nhập ĐÚNG mã này mới nhận được dữ liệu.
// Hãy đổi thành mã riêng của nhóm để không trùng với nhóm khác.
#define MQTT_HOST   "broker.emqx.io"
#define MQTT_PORT   1883
#define DEVICE_ID   "utc-dtys-nhom32"
// USE_MQTT: 1 = có gửi qua server trung gian (xem từ xa qua Internet)
//           0 = CHỈ dùng mạng local -> phản hồi nhanh nhất, không bị khựng khi mạng Internet yếu
#define USE_MQTT        1
// Qua server trung gian: gom 5 gói thành 1 (2 gói/giây) để đỡ nghẽn. Web local vẫn 10 gói/giây.
#define MQTT_DATA_EVERY 5

// ---------- 4. Phần cứng ----------
#define PIN_SDA     21
#define PIN_SCL     22
#define PIN_BUZZER  32      // còi: PCB nối D34 (chỉ là chân vào) -> câu dây D34 sang D32. Mạch cắm testboard thì đặt lại 15
#define PIN_POWER_LED 5     // LED nguồn: sáng khi ESP32 hoạt động (giống mạch cũ: GPIO5)
#define BUZZER_ACTIVE_HIGH 1 // 1: mức HIGH là kêu (buzzer active thường dùng), 0: ngược lại

// ---------- 5. Ngưỡng cảnh báo mặc định (sửa được trên web) ----------
#define DEF_BPM_LOW    50
#define DEF_BPM_HIGH   120
#define DEF_SPO2_LOW   94
#define ALARM_HOLD_S   3     // vượt ngưỡng liên tục bao nhiêu giây thì mới báo động

// ---------- 6. Hệ số SpO2 = a·R + b (hiệu chuẩn bằng hồi quy tuyến tính với máy đo chuẩn) ----------
// R = tỉ số (AC_red/DC_red)/(AC_ir/DC_ir), hiện trên web ở dòng "Tỉ số R".
// a = hệ số góc (âm: R tăng thì SpO2 giảm), b = hệ số chặn.
// Dùng khi SPO2_MODE = 1 (mục 9). Sửa ở đây rồi nạp lại code là có hiệu lực.
#define DEF_COEF_A     -25.0f   // hệ số góc a
#define DEF_COEF_B     110.0f   // hệ số chặn b

// ---------- 7. Màn hình OLED (nối chung I2C với MAX30102: SDA 21, SCL 22) ----------
#define USE_OLED      1      // 1 = có OLED, 0 = không dùng
#define OLED_SH1106   0      // 0 = chip SSD1306 (màn 0.96" phổ biến), 1 = chip SH1106 (màn 1.3")
#define OLED_HEIGHT   64     // 64 = màn 128x64, 32 = màn 128x32
#define OLED_ADDR     0x3C   // nếu không lên hình thử 0x3D

// ---------- 8. Hiển thị BPM (chống số nhảy liên tục) ----------
// Vài giây đầu số BPM chạy theo giá trị đo, sau đó GIỮ NGUYÊN.
// Chỉ đổi khi nhịp tim thật sự thay đổi: lệch >= BPM_HOLD_BAND liên tục BPM_HOLD_S giây.
// Muốn khóa hẳn đến khi bỏ tay ra: đặt BPM_HOLD_BAND 255 (khi đó còi báo nhịp cao/thấp sẽ không phản ứng nếu nhịp đổi giữa chừng).
#define BPM_SETTLE_S   3     // giây
#define BPM_HOLD_BAND  5     // BPM
#define BPM_HOLD_S     5     // giây

// ---------- 9. Cách tính SpO2 hiển thị ----------
// 0 = thuật toán Maxim (bảng tra có sẵn): với module MAX30102 thường báo 99–100 % gần như cố định
// 1 = công thức hiệu chuẩn SpO2 = a·R + b (mục 6) -> đổi theo tín hiệu thật, chỉnh được bằng hiệu chuẩn
#define SPO2_MODE      1
