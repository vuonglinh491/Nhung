#ifndef ALARMMANAGER_H
#define ALARMMANAGER_H

#include <Arduino.h>

class AlarmManager {
public:
    // Constructor nhận chân còi Passive Buzzer
    explicit AlarmManager(uint8_t buzzerPin);

    void begin();
    void success(); // Âm báo thành công (ví dụ: mở cửa thành công)
    void error();   // Âm báo lỗi (ví dụ: sai mật khẩu, thẻ không hợp lệ)
    void warning(); // Âm báo khi hệ thống đang khóa
    void alarm();   // Âm báo động nhiệt độ/độ ẩm cao
    void stop();    // Tắt còi hoàn toàn
    void update();  // Hàm cập nhật nhịp âm thanh không chặn

private:
    enum class ToneMode {
        None,
        Success,
        Error,
        Warning,
        Alarm
    };

    uint8_t buzzerPin;
    ToneMode toneMode;
    unsigned long patternStartMs;
    bool toneOn;
};

#endif
