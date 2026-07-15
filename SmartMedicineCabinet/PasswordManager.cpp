#include "PasswordManager.h"
#include <ctype.h>
#include <string.h>

PasswordManager::PasswordManager(Keypad& keypadRef)
    : keypad(keypadRef), inputLength(0), correct(false), locked(false),
      lockUntilMs(0), wrongAttempts(0), lastAttemptWrong(false) {
    input[0] = '\0';
}

void PasswordManager::begin() {
    reset();
}

void PasswordManager::update() {
    // Nếu hệ thống đang bị khóa
    if (locked) {
        if (millis() >= lockUntilMs) {
            locked = false;
            wrongAttempts = 0;
            lastAttemptWrong = false;
            clear();
        } else {
            // Khi bị khóa, bỏ qua mọi thao tác nhấn phím
            return;
        }
    }

    char key = keypad.getKey();
    if (!key) {
        return;
    }

    // Nhấn phím '*' để xóa toàn bộ các kí tự đã nhập
    if (key == '*') {
        clear();
        return;
    }

    // Nhấn phím '#' để xác nhận mật khẩu
    if (key == '#') {
        if (inputLength > 0) {
            // So sánh mật khẩu nhập với mật khẩu mặc định cấu hình
            correct = (strncmp(input, PASSWORD, PASSWORD_LENGTH) == 0);
            if (correct) {
                lastAttemptWrong = false;
                wrongAttempts = 0;
                inputLength = 0;
                input[0] = '\0';
            } else {
                lastAttemptWrong = true;
                wrongAttempts++;
                inputLength = 0;
                input[0] = '\0';
                
                // Nếu sai quá số lần quy định thì khóa hệ thống
                if (wrongAttempts >= MAX_WRONG_ATTEMPTS) {
                    locked = true;
                    lockUntilMs = millis() + LOCK_DURATION_MS;
                }
            }
        }
        return;
    }

    // Nhập các kí tự số (0-9) và chỉ nhận tối đa 4 kí tự (PASSWORD_LENGTH)
    if (isdigit(key) && inputLength < PASSWORD_LENGTH) {
        input[inputLength++] = key;
        input[inputLength] = '\0';
        correct = false;
        lastAttemptWrong = false;
    }
}

void PasswordManager::reset() {
    clear();
    correct = false;
    locked = false;
    lastAttemptWrong = false;
    wrongAttempts = 0;
    lockUntilMs = 0;
}

bool PasswordManager::isCorrect() const {
    return correct;
}

const char* PasswordManager::getInput() const {
    return input;
}

void PasswordManager::clear() {
    inputLength = 0;
    input[0] = '\0';
    correct = false;
    lastAttemptWrong = false;
}

bool PasswordManager::hasInput() const {
    return inputLength > 0;
}

bool PasswordManager::isLocked() const {
    return locked;
}

unsigned long PasswordManager::getLockRemainingMs() const {
    if (!locked) {
        return 0;
    }
    unsigned long now = millis();
    return (lockUntilMs > now) ? (lockUntilMs - now) : 0;
}

bool PasswordManager::wasLastAttemptWrong() const {
    return lastAttemptWrong;
}

void PasswordManager::resetWrongAttemptState() {
    lastAttemptWrong = false;
}
