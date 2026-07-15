#ifndef PASSWORDMANAGER_H
#define PASSWORDMANAGER_H

#include <Arduino.h>
#include <Keypad.h>

#include "config.h"

class PasswordManager {
public:
    // Constructor nhận tham chiếu tới bàn phím Keypad 4x4
    explicit PasswordManager(Keypad& keypadRef);

    void begin();
    void update();                       // Hàm cập nhật đọc phím không chặn
    void reset();                        // Khởi động lại toàn bộ trạng thái nhập và khóa
    bool isCorrect() const;              // Kiểm tra mật khẩu vừa nhập có đúng không
    const char* getInput() const;        // Lấy chuỗi mật khẩu đang nhập
    void clear();                        // Xóa mật khẩu đang nhập dở
    bool hasInput() const;               // Kiểm tra xem người dùng đang có nhập kí tự nào không
    bool isLocked() const;               // Kiểm tra hệ thống có đang bị khóa (sau 3 lần sai) không
    unsigned long getLockRemainingMs() const; // Lấy thời gian khóa còn lại (miligiây)
    bool wasLastAttemptWrong() const;    // Kiểm tra lần nhập trước đó có bị sai không
    void resetWrongAttemptState();       // Xóa cờ trạng thái báo sai mật khẩu

private:
    Keypad& keypad;
    char input[PASSWORD_LENGTH + 1];
    uint8_t inputLength;
    bool correct;
    bool locked;
    unsigned long lockUntilMs;
    uint8_t wrongAttempts;
    bool lastAttemptWrong;
};

#endif
