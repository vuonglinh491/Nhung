#ifndef LOCKMANAGER_H
#define LOCKMANAGER_H

#include <Arduino.h>
#include <Servo.h>

#include "config.h"

class LockManager {
public:
    // Constructor nhận đối tượng Servo điều khiển cơ cấu chốt khóa
    explicit LockManager(Servo& servoRef);

    void begin();
    void openDoor();  // Điều khiển Servo xoay tới góc mở (90 độ)
    void closeDoor(); // Điều khiển Servo xoay về góc đóng (0 độ)
    void update();    // Tự động đóng cửa sau 5 giây (DOOR_OPEN_DURATION_MS) không chặn
    bool isOpen() const; // Kiểm tra xem cửa có đang ở trạng thái mở hay không

private:
    Servo& servo;
    bool open;
    unsigned long openStartedAtMs;
};

#endif
