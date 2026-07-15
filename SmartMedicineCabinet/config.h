#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// --- Cấu hình màn hình LCD I2C 20x4 ---
constexpr uint8_t LCD_ADDRESS = 0x27;   // Địa chỉ I2C của màn hình LCD
constexpr uint8_t LCD_COLUMNS = 20;     // Số cột của LCD
constexpr uint8_t LCD_ROWS = 4;         // Số hàng của LCD

// --- Khai báo chân kết nối cảm biến và thiết bị ngoại vi ---
constexpr uint8_t DHT_PIN = 2;          // Chân kết nối cảm biến nhiệt độ, độ ẩm DHT22
constexpr uint8_t SERVO_PIN = 3;        // Chân phát tín hiệu điều khiển Servo SG90
constexpr uint8_t BUZZER_PIN = 4;       // Chân kết nối còi cảnh báo Passive Buzzer
constexpr uint8_t LED_GREEN_PIN = 5;    // Chân điều khiển LED xanh (Trạng thái bình thường)
constexpr uint8_t LED_RED_PIN = 6;      // Chân điều khiển LED đỏ (Cảnh báo/Sai mật khẩu)

// --- Chân kết nối Keypad 4x4 ---
constexpr uint8_t KEYPAD_ROW_PIN_1 = A0; // Hàng 1
constexpr uint8_t KEYPAD_ROW_PIN_2 = A1; // Hàng 2
constexpr uint8_t KEYPAD_ROW_PIN_3 = A2; // Hàng 3
constexpr uint8_t KEYPAD_ROW_PIN_4 = A3; // Hàng 4
constexpr uint8_t KEYPAD_COL_PIN_1 = 7;  // Cột 1
constexpr uint8_t KEYPAD_COL_PIN_2 = 8;  // Cột 2
constexpr uint8_t KEYPAD_COL_PIN_3 = 0;  // Cột 3 (Trùng chân TX, cần rút ra khi nạp code)
constexpr uint8_t KEYPAD_COL_PIN_4 = 1;  // Cột 4 (Trùng chân RX, cần rút ra khi nạp code)

// --- Chân kết nối RFID RC522 (Sử dụng chuẩn giao tiếp SPI) ---
constexpr uint8_t RFID_SS_PIN = 10;     // Chân SS (SDA) của module RFID
constexpr uint8_t RFID_RST_PIN = 9;     // Chân Reset của module RFID

// --- Các thông số cấu hình thời gian và ngưỡng an toàn ---
constexpr uint8_t PASSWORD_LENGTH = 4;                  // Độ dài của mật khẩu mở cửa
constexpr uint8_t MAX_WRONG_ATTEMPTS = 3;               // Số lần nhập sai tối đa trước khi khóa hệ thống
constexpr unsigned long DOOR_OPEN_DURATION_MS = 5000UL;  // Thời gian mở cửa tự động đóng lại (5 giây)
constexpr unsigned long LOCK_DURATION_MS = 30000UL;      // Thời gian khóa hệ thống khi sai quá 3 lần (30 giây)
constexpr unsigned long DHT_SAMPLE_INTERVAL_MS = 2000UL; // Khoảng thời gian đọc dữ liệu DHT22 (2 giây)
constexpr float TEMPERATURE_THRESHOLD = 30.0f;          // Ngưỡng nhiệt độ tối đa an toàn (30°C)
constexpr float HUMIDITY_THRESHOLD = 70.0f;             // Ngưỡng độ ẩm tối đa an toàn (70%)

// --- Khai báo biến toàn cục từ file config.cpp ---
extern const char PASSWORD[];                  // Mật khẩu mặc định của hệ thống
extern const uint8_t VALID_UIDS[][4];          // Danh sách các UID thẻ RFID được phép mở cửa
extern const uint8_t VALID_UID_COUNT;          // Số lượng thẻ RFID hợp lệ trong danh sách

#endif
