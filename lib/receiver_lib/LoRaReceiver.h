#ifndef LORA_RECEIVER_H
#define LORA_RECEIVER_H

#include "Protocol.h"
#include <Arduino.h>

class LoRaReceiverManager {
  public:
    LoRaReceiverManager();
    bool init();
    bool receivePacket(TrackerPacket &packet);

  private:
    void writeRegister(uint8_t reg, uint8_t value);
    uint8_t readRegister(uint8_t reg);
};

#endif