#include "DHTManager.h"
#include <math.h>

DHTManager::DHTManager(DHT& dhtSensorRef)
    : dhtSensor(dhtSensorRef), temperature(NAN), humidity(NAN), lastUpdateMs(0) {
}

void DHTManager::begin() {
    dhtSensor.begin();
    lastUpdateMs = 0;
    temperature = NAN;
    humidity = NAN;
    
    // Đọc lần đầu tiên để khởi tạo dữ liệu
    float newTemperature = dhtSensor.readTemperature();
    float newHumidity = dhtSensor.readHumidity();
    
    if (!isnan(newTemperature) && !isnan(newHumidity)) {
        temperature = newTemperature;
        humidity = newHumidity;
    }
}

void DHTManager::update() {
    unsigned long now = millis();
    // Đọc cảm biến không chặn mỗi 2 giây (DHT_SAMPLE_INTERVAL_MS)
    if (now - lastUpdateMs < DHT_SAMPLE_INTERVAL_MS) {
        return;
    }

    lastUpdateMs = now;

    float newTemperature = dhtSensor.readTemperature();
    float newHumidity = dhtSensor.readHumidity();

    // Chỉ cập nhật giá trị nếu dữ liệu đọc về hợp lệ (không phải NAN)
    if (!isnan(newTemperature) && !isnan(newHumidity)) {
        temperature = newTemperature;
        humidity = newHumidity;
    }
}

float DHTManager::getTemperature() const {
    return temperature;
}

float DHTManager::getHumidity() const {
    return humidity;
}

bool DHTManager::isTemperatureHigh() const {
    // Trả về true nếu nhiệt độ hiện tại cao hơn ngưỡng cho phép (30°C)
    return (temperature > TEMPERATURE_THRESHOLD);
}

bool DHTManager::isHumidityHigh() const {
    // Trả về true nếu độ ẩm hiện tại cao hơn ngưỡng cho phép (70%)
    return (humidity > HUMIDITY_THRESHOLD);
}
