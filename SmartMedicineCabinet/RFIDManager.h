#ifndef RFIDMANAGER_H
#define RFIDMANAGER_H

#include <Arduino.h>
#include <SPI.h>
#include <MFRC522.h>

#include "config.h"

class RFIDManager {
public:
    // Constructor nhận tham chiếu tới đối tượng RFID MFRC522
    explicit RFIDManager(MFRC522& rfidRef);

    void begin();
    void update();                 // Hàm cập nhật trạng thái quét thẻ không chặn
    bool isCardDetected() const;   // Kiểm tra xem có thẻ đang quẹt hay không
    bool isAuthorized() const;     // Kiểm tra xem thẻ vừa quẹt có hợp lệ không
    const uint8_t* getUID() const; // Lấy UID của thẻ vừa quẹt
    void clearCardState();         // Đặt lại trạng thái đọc thẻ để chuẩn bị cho lần quẹt tiếp theo

private:
    MFRC522& rfid;
    bool cardDetected;
    bool authorized;
    uint8_t uid[10];
    uint8_t uidSize;
};

#endif
