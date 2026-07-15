#include "RFIDManager.h"
#include <string.h>

RFIDManager::RFIDManager(MFRC522& rfidRef)
    : rfid(rfidRef), cardDetected(false), authorized(false), uidSize(0) {
    memset(uid, 0, sizeof(uid));
}

void RFIDManager::begin() {
    SPI.begin();
    rfid.PCD_Init();
    clearCardState();
}

void RFIDManager::update() {
    // Đặt lại các cờ trạng thái trước khi quét
    cardDetected = false;
    authorized = false;

    // Kiểm tra xem có thẻ mới đưa vào vùng đọc hay không
    if (!rfid.PICC_IsNewCardPresent()) {
        return;
    }

    // Đọc mã thẻ
    if (!rfid.PICC_ReadCardSerial()) {
        return;
    }

    // Ghi nhận phát hiện thẻ
    cardDetected = true;
    uidSize = rfid.uid.size;
    memcpy(uid, rfid.uid.uidByte, uidSize);

    // So sánh UID của thẻ vừa đọc với danh sách các UID hợp lệ
    for (uint8_t i = 0; i < VALID_UID_COUNT; ++i) {
        bool matched = true;
        for (uint8_t j = 0; j < uidSize; ++j) {
            if (uid[j] != VALID_UIDS[i][j]) {
                matched = false;
                break;
            }
        }
        if (matched) {
            authorized = true;
            break;
        }
    }

    // Dừng giao tiếp với thẻ hiện tại để tránh việc đọc lặp đi lặp lại liên tục
    rfid.PICC_HaltA();
    rfid.PCD_StopCrypto1();
}

bool RFIDManager::isCardDetected() const {
    return cardDetected;
}

bool RFIDManager::isAuthorized() const {
    return authorized;
}

const uint8_t* RFIDManager::getUID() const {
    return uid;
}

void RFIDManager::clearCardState() {
    cardDetected = false;
    authorized = false;
    uidSize = 0;
    memset(uid, 0, sizeof(uid));
}
