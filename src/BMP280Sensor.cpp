#include "BMP280Sensor.h"
#include <Arduino.h>

bool BMP280Sensor::begin() {
    if (!bmp.begin(0x76)) {     // HW-611 uses 0x76
        Serial.println("[BMP280] ERROR: Sensor not found!");
        initialized = false;
        return false;
    }

    bmp.setSampling(
        Adafruit_BMP280::MODE_NORMAL,
        Adafruit_BMP280::SAMPLING_X2,   // Temp oversampling
        Adafruit_BMP280::SAMPLING_X16,  // Pressure oversampling
        Adafruit_BMP280::FILTER_X16,    // IIR filter
        Adafruit_BMP280::STANDBY_MS_63  // Sampling interval
    );

    initialized = true;
    Serial.println("[BMP280] Ready");
    return true;
}

float BMP280Sensor::readTemperature() {
    if (!initialized) return NAN;
    return bmp.readTemperature();
}

float BMP280Sensor::readPressure() {
    if (!initialized) return NAN;
    return bmp.readPressure() / 100.0F; // Pa → hPa
}

void BMP280Sensor::printDebug() {
    if (!initialized) {
        Serial.println("[BMP280] Not initialized.");
        return;
    }

    Serial.print("[BMP280] Temp: ");
    Serial.print(readTemperature());
    Serial.print(" °C | Pressure: ");
    Serial.print(readPressure());
    Serial.println(" hPa");
}
