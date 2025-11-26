#pragma once
#include <Adafruit_BMP280.h>

class BMP280Sensor {
public:
    bool begin();
    float readTemperature();
    float readPressure();
    void printDebug();   

private:
    Adafruit_BMP280 bmp;
    bool initialized = false;
};
