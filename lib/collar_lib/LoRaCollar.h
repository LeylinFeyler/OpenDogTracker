#ifndef LORA_COLLAR_H
#define LORA_COLLAR_H

#include "../common/Protocol.h"
#include <Arduino.h>

class LoRaManager {
  public:
    LoRaManager();
    bool init();
    void sendPacket(TrackerPacket &packet);
    void setSleepMode();

  private:
    void writeRegister(uint8_t reg, uint8_t value);
    uint8_t readRegister(uint8_t reg);
};

#endif