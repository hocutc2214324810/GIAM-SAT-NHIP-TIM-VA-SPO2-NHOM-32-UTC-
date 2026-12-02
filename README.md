# GIAM-SAT-NHIP-TIM-VA-SPO2-NHOM-32-UTC-
GIAM SAT BPM VA SPO2
PL.1. Thông tin kho mã nguồn
Toàn bộ mã nguồn firmware của thiết bị được lưu công khai trên GitHub. Người đọc có thể xem trực tiếp trên trình duyệt hoặc tải về để nạp lại cho ESP32.
Bảng PL.1. Thông tin kho mã nguồn
Mục	Nội dung
Tên kho	GIAM-SAT-NHIP-TIM-VA-SPO2-NHOM-32-UTC-
Đường dẫn	https://github.com/hocutc2214324810/GIAM-SAT-NHIP-TIM-VA-SPO2-NHOM-32-UTC-
Tài khoản chủ kho	hocutc2214324810
Nội dung	Firmware ESP32 (Arduino): đọc MAX30102, lọc PPG, tính BPM và SpO2, hiển thị OLED, web server, MQTT
Quyền truy cập	Công khai, không cần đăng nhập để xem và tải về
PL.2. Cách truy cập
Có hai cách mở kho mã nguồn, không cần tài khoản GitHub.
Cách 1 – Quét mã QR bằng điện thoại
1.	Mở ứng dụng Camera (iPhone hoặc Android) hoặc chức năng quét mã QR của Zalo.
2.	Hướng camera vào mã QR ở Hình PL.1, giữ yên khoảng 1–2 giây.
3.	Chạm vào đường link hiện ra trên màn hình, trang GitHub của kho sẽ mở trong trình duyệt.
Cách 2 – Gõ đường dẫn trên máy tính
1.	Mở trình duyệt (Chrome, Edge, Firefox…).
2.	Gõ chính xác đường dẫn ở mục PL.1 vào thanh địa chỉ, chú ý dấu gạch ngang ở cuối tên kho.
3.	Nhấn Enter. Trang kho hiện danh sách file và nội dung README.
Nếu trang báo “404 – Page not found”, hãy kiểm tra lại đường dẫn đã gõ, hoặc liên hệ nhóm để xác nhận kho vẫn đang ở chế độ công khai.
PL.3. Các file chính của chương trình
Chương trình gồm 6 file mã nguồn và file cấu hình dự án platformio.ini, đặt chung trong thư mục HeartMonitor. Muốn đổi thông số, người dùng chỉ cần sửa config.h.
Bảng PL.2. Các file chính của chương trình
File	Số dòng	Vai trò
HeartMonitor.ino	10	File mở bằng Arduino IDE, chỉ dẫn tới main.cpp
main.cpp	905	Chương trình chính: đọc MAX30102, phát hiện nhịp, tính R và SpO2, cảnh báo, web server, WebSocket, MQTT, lưu lịch sử
config.h	72	Cấu hình: WiFi, MQTT, mã thiết bị, ngưỡng cảnh báo, hệ số hiệu chuẩn a, b
ppg_filter.h	121	Bộ lọc PPG (trung vị 5 mẫu, thông cao 0,5 Hz, thông thấp 4 Hz) và bộ phát hiện đỉnh
oled_display.h	187	Hiển thị BPM, SpO2, sóng PPG và cảnh báo trên màn OLED
web_page.h	1041	Giao diện web (HTML, CSS, JavaScript) lưu trong bộ nhớ ESP32
platformio.ini		Cấu hình dự án cho VS Code + PlatformIO: board ESP32, tốc độ Serial, danh sách thư viện tự tải
PL.4. Tải mã nguồn về máy
Cách đơn giản nhất là tải file nén ZIP, không cần cài Git.
Cách 1 – Tải file ZIP
1.	Mở trang kho (mục PL.2).
2.	Bấm nút màu xanh Code ở phía trên danh sách file.
3.	Chọn Download ZIP.
4.	Giải nén file vừa tải. Thư mục giải nén ra là thư mục dự án, chứa file platformio.ini.
Cách 2 – Dùng Git (cho người đã cài Git)
git clone https://github.com/hocutc2214324810/GIAM-SAT-NHIP-TIM-VA-SPO2-NHOM-32-UTC-.git
Lệnh trên tải toàn bộ kho kèm lịch sử chỉnh sửa về thư mục hiện tại.
PL.5. Nạp chương trình cho ESP32 bằng VS Code + PlatformIO
Nhóm biên dịch và nạp chương trình bằng VS Code với tiện ích PlatformIO, qua cáp USB nối máy tính với ESP32. Thư viện được khai báo trong platformio.ini nên PlatformIO tự tải, không phải cài tay.
Bước 1 – Cài công cụ
1.	Cài Visual Studio Code (https://code.visualstudio.com).
2.	Mở VS Code, vào Extensions (Ctrl+Shift+X), tìm PlatformIO IDE, bấm Install, rồi khởi động lại VS Code.
Bước 2 – Mở dự án
1.	File → Open Folder, chọn thư mục vừa giải nén (thư mục chứa platformio.ini).
2.	Lần mở đầu tiên, PlatformIO tự tải nền tảng ESP32 và các thư viện, mất vài phút và cần Internet.
Nội dung platformio.ini tham khảo (nếu kho đã có file này thì giữ nguyên file của kho):
[env:esp32dev]
platform = espressif32
board = esp32dev
framework = arduino
monitor_speed = 115200
lib_deps =
    sparkfun/SparkFun MAX3010x Pulse and Proximity Sensor Library
    adafruit/Adafruit SSD1306
    adafruit/Adafruit SH110X
    adafruit/Adafruit GFX Library
    links2004/WebSockets
    knolleary/PubSubClient
Bảng PL.3. Các thư viện sử dụng
Thư viện	Dùng cho
SparkFun MAX3010x	Đọc cảm biến MAX30102
Adafruit SSD1306 / SH110X, Adafruit GFX	Màn OLED 0,96 inch / 1,3 inch
WebSockets (Markus Sattler)	Gửi sóng PPG lên web thời gian thực
PubSubClient (Nick O’Leary)	Gửi dữ liệu qua MQTT
WiFi, WebServer, LittleFS, Preferences, ESPmDNS có sẵn trong nền tảng ESP32.
Bước 3 – Sửa config.h
•	WIFI_LIST: thay bằng tên và mật khẩu WiFi 2,4 GHz của bạn (chỉ cần khi muốn xem từ xa qua MQTT).
•	DEF_COEF_A = -25.0f, DEF_COEF_B = 107.31f: hệ số hiệu chuẩn SpO2 (Chương 4).
•	OLED_SH1106: để 0 với màn 0,96 inch, 1 với màn 1,3 inch; màn không lên hình thì thử OLED_ADDR 0x3D.
Bước 4 – Build, nạp và theo dõi
Dùng các nút trên thanh trạng thái màu xanh ở đáy cửa sổ VS Code:
1.	Build (biểu tượng dấu tích): biên dịch, kết thúc báo SUCCESS.
2.	Upload (biểu tượng mũi tên sang phải): nạp vào ESP32. Nếu báo lỗi kết nối, giữ nút BOOT trên ESP32 khi dòng Connecting… hiện ra.
3.	Serial Monitor (biểu tượng phích cắm): xem thông báo khởi động ở tốc độ 115200.
Máy không nhận cổng COM thì cài driver USB–UART của board (CP210x hoặc CH340, xem chip in trên board).
Cách khác: chương trình vẫn mở được bằng Arduino IDE. Mở HeartMonitor.ino, chọn board ESP32 Dev Module, cài các thư viện trong Bảng PL.3 rồi bấm Upload.
Sơ đồ nối dây: MAX30102 và OLED chung bus I²C (SDA → GPIO21, SCL → GPIO22, VCC 3,3 V, GND), còi → GPIO32, LED nguồn → GPIO5.
PL.6. Sử dụng thiết bị sau khi nạp
Sau khi cấp nguồn, ESP32 tự phát WiFi riêng; điện thoại kết nối vào là xem được, không cần Internet.
1.	Trên điện thoại hoặc máy tính, kết nối WiFi UTC-HeartMonitor, mật khẩu 12345678.
2.	Mở trình duyệt, vào http://192.168.4.1.
3.	Nhập họ tên và email người đo để đăng nhập.
4.	Đặt đầu ngón tay lên cảm biến, giữ yên. Sau 3–5 giây, BPM, SpO2 và sóng PPG hiện trên OLED và trên web.
5.	Trong mục Data Log, bấm xuất file để tải data_log.csv (các cột Date, Time, BPM, SpO2, R, Alarm), mở được bằng Excel.
Xem từ xa qua Internet: ESP32 phải bắt được một mạng trong WIFI_LIST; trên trang web nhập mã thiết bị utc-dtys-nhom32 để nhận dữ liệu qua MQTT (broker.emqx.io).
