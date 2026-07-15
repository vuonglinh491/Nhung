#include "LockManager.h"

LockManager::LockManager(Servo& servoRef)
    : servo(servoRef), open(false), openStartedAtMs(0) {
}

void LockManager::begin() {
    servo.attach(SERVO_PIN);
    closeDoor();
}

void LockManager::openDoor() {
    open = true;
    openStartedAtMs = millis();
    servo.write(90); // Quay Servo sang góc 90 độ để mở khóa
}

void LockManager::closeDoor() {
    open = false;
    servo.write(0);  // Quay Servo về góc 0 độ để đóng khóa
}

void LockManager::update() {
    // Tự động đóng cửa nếu cửa đang mở và đã mở quá thời gian quy định (5 giây)
    if (open && (millis() - openStartedAtMs >= DOOR_OPEN_DURATION_MS)) {
        closeDoor();
    }
}

bool LockManager::isOpen() const {
    return open;
}
