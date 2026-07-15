#include <Arduino.h>
#include <DHT.h>
#include <Keypad.h>
#include <LiquidCrystal_I2C.h>
#include <MFRC522.h>
#include <Servo.h>
#include <SPI.h>

#include "config.h"
#include "AlarmManager.h"
#include "Display.h"
#include "DHTManager.h"
#include "LockManager.h"
#include "PasswordManager.h"
#include "RFIDManager.h"

// --- Khởi tạo các đối tượng điều khiển thiết bị ngoại vi ---
LiquidCrystal_I2C lcd(LCD_ADDRESS, LCD_COLUMNS, LCD_ROWS);
Display display(lcd);

MFRC522 rfid(RFID_SS_PIN, RFID_RST_PIN);
RFIDManager rfidManager(rfid);

// Sơ đồ phím của Keypad 4x4
char keyMap[4][4] = {
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}
};

// Chân kết nối hàng và cột của Keypad
byte rowPins[] = {KEYPAD_ROW_PIN_1, KEYPAD_ROW_PIN_2, KEYPAD_ROW_PIN_3, KEYPAD_ROW_PIN_4};
byte colPins[] = {KEYPAD_COL_PIN_1, KEYPAD_COL_PIN_2, KEYPAD_COL_PIN_3, KEYPAD_COL_PIN_4};
Keypad keypad(makeKeymap(keyMap), rowPins, colPins, 4, 4);
PasswordManager passwordManager(keypad);

DHT dht(DHT_PIN, DHT22);
DHTManager dhtManager(dht);

AlarmManager alarmManager(BUZZER_PIN);
Servo servo;
LockManager lockManager(servo);

// --- Các biến trạng thái hệ thống ---
bool isStartupActive = true;       // Cờ báo hiệu đang trong 2 giây khởi động
unsigned long startupTimeMs = 0;   // Lưu mốc thời gian bắt đầu khởi động
bool lastWarningState = false;      // Lưu trạng thái cảnh báo của vòng lặp trước để tắt còi

// Máy trạng thái tin nhắn tạm thời (Success/Error feedback)
enum class TemporaryMessage {
    None,
    PasswordAccepted,
    PasswordDenied,
    RfidAccepted,
    RfidDenied
};

TemporaryMessage activeMessage = TemporaryMessage::None;
unsigned long messageUntilMs = 0;

// Hàm thiết lập hiển thị tin nhắn tạm thời trong một khoảng thời gian
void showTemporaryMessage(TemporaryMessage message, unsigned long durationMs) {
    activeMessage = message;
    messageUntilMs = millis() + durationMs;
}

void setup() {
    // Cấu hình chân điều khiển LED xanh và đỏ
    pinMode(LED_GREEN_PIN, OUTPUT);
    pinMode(LED_RED_PIN, OUTPUT);
    
    // Trạng thái ban đầu: LED xanh sáng, LED đỏ tắt
    digitalWrite(LED_GREEN_PIN, HIGH);
    digitalWrite(LED_RED_PIN, LOW);

    // Khởi tạo các module con
    display.begin();
    rfidManager.begin();
    passwordManager.begin();
    dhtManager.begin();
    alarmManager.begin();
    lockManager.begin();

    // Lưu mốc thời gian bắt đầu và hiển thị màn hình khởi tạo
    startupTimeMs = millis();
    isStartupActive = true;
    display.showStartup();
    display.update();
}

void loop() {
    // 1. Xử lý khoảng thời gian khởi động 2 giây đầu tiên không chặn
    if (isStartupActive) {
        if (millis() - startupTimeMs >= 2000UL) {
            isStartupActive = false;
            display.showHome();
        } else {
            display.update();
            return; // Chưa xử lý các logic nghiệp vụ khác
        }
    }

    // 2. Cập nhật dữ liệu từ các cảm biến và trạng thái module con
    dhtManager.update();
    lockManager.update();
    alarmManager.update();

    // Trình quản lý mật khẩu tự cập nhật trạng thái phím nhấn
    passwordManager.update();

    // Lấy thông số môi trường
    float currentTemp = dhtManager.getTemperature();
    float currentHumi = dhtManager.getHumidity();
    bool warningActive = dhtManager.isTemperatureHigh() || dhtManager.isHumidityHigh();
    bool systemLocked = passwordManager.isLocked();

    // 3. Quét thẻ RFID nếu hệ thống không bị khóa và cửa không mở sẵn
    if (!systemLocked && !lockManager.isOpen()) {
        rfidManager.update();
        if (rfidManager.isCardDetected()) {
            if (rfidManager.isAuthorized()) {
                lockManager.openDoor();
                showTemporaryMessage(TemporaryMessage::RfidAccepted, 2000UL);
                alarmManager.success();
            } else {
                showTemporaryMessage(TemporaryMessage::RfidDenied, 2000UL);
                alarmManager.error();
            }
            rfidManager.clearCardState(); // Đặt lại trạng thái quét thẻ
        }
    } else {
        // Nếu bị khóa hoặc cửa đang mở, xóa mọi trạng thái quét thẻ chờ
        rfidManager.clearCardState();
    }

    // 4. Xử lý kết quả kiểm tra mật khẩu từ Keypad
    if (!systemLocked && !lockManager.isOpen()) {
        if (passwordManager.isCorrect()) {
            lockManager.openDoor();
            showTemporaryMessage(TemporaryMessage::PasswordAccepted, 2000UL);
            alarmManager.success();
            passwordManager.reset();
        } else if (passwordManager.wasLastAttemptWrong()) {
            showTemporaryMessage(TemporaryMessage::PasswordDenied, 2000UL);
            alarmManager.error();
            passwordManager.resetWrongAttemptState(); // Xóa trạng thái sai để tránh lặp lại
        }
    }

    // 5. Cập nhật các thông số hiển thị lên màn hình LCD
    display.setTemperature(currentTemp);
    display.setHumidity(currentHumi);
    display.setDoorOpen(lockManager.isOpen());
    display.setLocked(systemLocked);
    display.setPasswordInput(passwordManager.getInput());
    display.setCountdown(passwordManager.getLockRemainingMs() / 1000UL);

    // 6. Quyết định màn hình hiển thị và trạng thái LED/Buzzer theo thứ tự ưu tiên
    bool showMessageActive = (activeMessage != TemporaryMessage::None) && (millis() < messageUntilMs);

    if (showMessageActive) {
        // --- Ưu tiên 1: Hiển thị phản hồi tạm thời ---
        switch (activeMessage) {
            case TemporaryMessage::PasswordAccepted:
                display.showPasswordAccepted();
                digitalWrite(LED_GREEN_PIN, HIGH);
                digitalWrite(LED_RED_PIN, LOW);
                break;
            case TemporaryMessage::PasswordDenied:
                display.showPasswordDenied();
                digitalWrite(LED_GREEN_PIN, LOW);
                digitalWrite(LED_RED_PIN, HIGH);
                break;
            case TemporaryMessage::RfidAccepted:
                display.showRfidAccepted();
                digitalWrite(LED_GREEN_PIN, HIGH);
                digitalWrite(LED_RED_PIN, LOW);
                break;
            case TemporaryMessage::RfidDenied:
                display.showRfidDenied();
                digitalWrite(LED_GREEN_PIN, LOW);
                digitalWrite(LED_RED_PIN, HIGH);
                break;
            default:
                break;
        }
    } else {
        // Hết thời hạn hiển thị tin nhắn phản hồi tạm thời
        activeMessage = TemporaryMessage::None;

        if (systemLocked) {
            // --- Ưu tiên 2: Trạng thái khóa hệ thống (30s) ---
            display.showLockCountdown();
            digitalWrite(LED_GREEN_PIN, LOW);
            digitalWrite(LED_RED_PIN, HIGH);
            alarmManager.warning();
            lastWarningState = true;
        } else if (warningActive) {
            // --- Ưu tiên 3: Cảnh báo quá nhiệt độ hoặc độ ẩm ---
            display.showWarning();
            digitalWrite(LED_GREEN_PIN, LOW);
            digitalWrite(LED_RED_PIN, HIGH);
            alarmManager.alarm();
            lastWarningState = true;
        } else {
            // --- Ưu tiên 4 & 5: Trạng thái bình thường hoặc đang nhập mật khẩu ---
            if (passwordManager.hasInput()) {
                display.showPasswordEntry();
            } else {
                display.showHome();
            }
            
            digitalWrite(LED_GREEN_PIN, HIGH);
            digitalWrite(LED_RED_PIN, LOW);

            // Kiểm tra sườn xuống: Tắt còi cảnh báo khi hệ thống trở lại bình thường
            if (lastWarningState) {
                alarmManager.stop();
                lastWarningState = false;
            }
        }
    }

    // 7. Render giao diện lên màn hình LCD
    display.update();
}
