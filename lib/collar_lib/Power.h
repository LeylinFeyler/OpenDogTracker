#ifndef POWER_H
#define POWER_H

#include <Arduino.h>

class PowerManager {
  public:
    PowerManager();
    void init();
    uint8_t getBatteryPercentage();
    void enterDeepSleep(uint32_t seconds);
};

#endif