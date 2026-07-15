# Smart Medicine Cabinet - Tủ Thuốc Thông Minh Arduino

Dự án tủ thuốc thông minh sử dụng Arduino Uno R3 để giám sát điều kiện bảo quản thuốc (nhiệt độ & độ ẩm) và quản lý quyền truy cập đóng/mở tủ bằng mật khẩu hoặc thẻ RFID RC522. 

## 1. Thành phần phần cứng
* Arduino Uno R3
* Màn hình LCD I2C 20x4
* Cảm biến nhiệt độ, độ ẩm DHT22
* Module đầu đọc thẻ RFID RC522
* Bàn phím Keypad 4x4
* Động cơ Servo SG90
* LED xanh (báo trạng thái bình thường)
* LED đỏ (báo trạng thái lỗi / cảnh báo)
* Passive Buzzer (còi báo động)
* Điện trở 220Ω (2 cái)
* Nguồn ngoài 5V ổn áp cho Servo SG90 (không dùng trực tiếp nguồn 5V từ Arduino để tránh sụt áp gây reset chip).

---

## 2. Sơ đồ đấu nối dây (Wiring Diagram)

### LCD I2C 20x4
* VCC  → 5V (Arduino)
* GND  → GND (Arduino)
* SDA  → Analog A4 (SDA)
* SCL  → Analog A5 (SCL)

### Cảm biến DHT22
* VCC  → 5V (Arduino)
* DATA → Digital D2 (Sử dụng điện trở kéo lên 10kΩ nếu module không tích hợp sẵn)
* GND  → GND (Arduino)

### Động cơ Servo SG90
* Signal → Digital D3
* VCC    → Nguồn ngoài 5V (+)
* GND    → GND nguồn ngoài chung với GND của Arduino (-)

### Passive Buzzer (Còi chíp thụ động)
* (+) → Digital D4
* (-) → GND (Arduino)

### Hệ thống LED chỉ thị
* **LED xanh**: Anode → Điện trở 220Ω → Digital D5 | Cathode → GND
* **LED đỏ**: Anode → Điện trở 220Ω → Digital D6 | Cathode → GND

### Bàn phím Keypad 4x4
* R1 → Analog A0
* R2 → Analog A1
* R3 → Analog A2
* R4 → Analog A3
* C1 → Digital D7
* C2 → Digital D8
* C3 → Digital D0 (Chân RX của Serial) - **LƯU Ý: Phải rút dây này khi nạp chương trình**
* C4 → Digital D1 (Chân TX của Serial) - **LƯU Ý: Phải rút dây này khi nạp chương trình**

### Module RFID RC522
* SDA (SS) → Digital D10
* RST      → Digital D9
* MOSI     → Digital D11 (SPI)
* MISO     → Digital D12 (SPI)
* SCK      → Digital D13 (SPI)
* 3.3V     → Nguồn 3.3V của Arduino (**LƯU Ý: Không cắm 5V làm hỏng module**)
* GND      → GND (Arduino)

---

## 3. Các thư viện cần thiết (Libraries Required)
Cần cài đặt các thư viện sau qua Library Manager của Arduino IDE trước khi biên dịch:
1. `LiquidCrystal_I2C` (by Frank de Brabander)
2. `DHT sensor library` (by Adafruit)
3. `Adafruit Unified Sensor` (by Adafruit - thư viện phụ trợ cho DHT)
4. `MFRC522` (by GithubCommunity)
5. `Keypad` (by Mark Stanley, Alexander Brevig)
6. `Servo` (Tích hợp sẵn trong Arduino IDE)

---

## 4. Hướng dẫn sử dụng
* **Khởi động**: Khi cấp nguồn, màn hình hiển thị lời chào `"SMART MEDICINE CABINET - Dang khoi tao..."` trong 2 giây để ổn định cảm biến.
* **Màn hình chính**: Hiển thị Nhiệt độ (°C), Độ ẩm (%), Trạng thái cửa (`LOCK` / `OPEN`), Trạng thái hệ thống (`NORMAL` / `WARNING`).
* **Mở cửa bằng mật khẩu**: Nhập mật khẩu qua Keypad (Mật khẩu mặc định là **`1234`**), sau đó nhấn phím `#` để xác thực. Nhấn phím `*` để xóa toàn bộ ký tự đang nhập dở.
  * Nếu đúng: LCD báo `"MAT KHAU DUNG / DANG MO CUA"`, còi phát âm báo thành công, Servo mở chốt góc 90° trong 5 giây rồi tự động quay về 0° để đóng chốt.
  * Nếu sai: LCD báo `"SAI MAT KHAU / VUI LONG THU LAI"`, còi phát âm báo lỗi, LED đỏ sáng.
  * Nếu sai 3 lần liên tiếp: Bàn phím và RFID sẽ bị khóa trong 30 giây. LCD hiển thị đếm ngược thời gian khóa còn lại, còi chíp tít cảnh báo ngắt quãng, LED đỏ sáng liên tục.
* **Mở cửa bằng RFID**: Quẹt thẻ RFID đã được khai báo UID trong tệp `config.cpp` qua đầu đọc RC522.
  * Thẻ hợp lệ: Mở cửa giống như nhập đúng mật khẩu.
  * Thẻ không hợp lệ: LCD báo `"THE KHONG HOP LE"`, còi báo lỗi, LED đỏ sáng.
* **Giám sát môi trường**: Cảm biến DHT22 tự động cập nhật dữ liệu bảo quản mỗi 2 giây. Nếu nhiệt độ > 30°C hoặc độ ẩm > 70%:
  * Hệ thống phát còi báo động liên tục, LED đỏ sáng liên tục, LED xanh tắt.
  * LCD chuyển sang màn hình hiển thị `"CANH BAO! / NHIET DO/DO AM CAO"` kèm theo thông số thực tế để người dùng kịp thời điều chỉnh điều kiện bảo quản.
  * Khi các giá trị trở lại ngưỡng an toàn, hệ thống tự động tắt cảnh báo, bật LED xanh.
