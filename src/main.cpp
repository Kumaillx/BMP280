#include <Arduino.h>
#include "BMP280Sensor.h"

BMP280Sensor bmp280;

void setup() {
    Serial.begin(115200);
    delay(1000);

    Serial.println("=== BMP280 Industrial Test ===");

    if (!bmp280.begin()) {
        Serial.println("BMP280 INIT FAILED. REBOOTING...");
        delay(3000);
        ESP.restart();
    }
}

void loop() {
    bmp280.printDebug();
    delay(2000); // Industrial sampling interval
}
