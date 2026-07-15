#ifndef DHTMANAGER_H
#define DHTMANAGER_H

#include <Arduino.h>
#include <DHT.h>

#include "config.h"

class DHTManager {
public:
    // Constructor nhận tham chiếu tới đối tượng cảm biến DHT
    explicit DHTManager(DHT& dhtSensorRef);

    void begin();
    void update(); // Hàm cập nhật đọc cảm biến không chặn
    float getTemperature() const;
    float getHumidity() const;
    bool isTemperatureHigh() const; // Kiểm tra nhiệt độ có vượt ngưỡng
    bool isHumidityHigh() const;    // Kiểm tra độ ẩm có vượt ngưỡng

private:
    DHT& dhtSensor;
    float temperature;
    float humidity;
    unsigned long lastUpdateMs;
};

#endif
