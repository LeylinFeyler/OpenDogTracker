#include "LoRaReceiver.h"
#include "ConfigReceiver.h"
#include <SPI.h>

#define REG_FIFO 0x00
#define REG_OP_MODE 0x01
#define REG_FRF_MSB 0x06
#define REG_FRF_MID 0x07
#define REG_FRF_LSB 0x08
#define REG_PA_CONFIG 0x09
#define REG_FIFO_RX_BASE_ADDR 0x0f
#define REG_FIFO_ADDR_PTR 0x0d
#define REG_IRQ_FLAGS 0x12
#define REG_RX_NB_BYTES 0x13
#define REG_MODEM_CONFIG_1 0x1d
#define REG_MODEM_CONFIG_2 0x1e

#define MODE_LONG_RANGE_MODE 0x80
#define MODE_SLEEP 0x00
#define MODE_STDBY 0x01
#define MODE_RX_CONTINUOUS 0x05

LoRaReceiverManager::LoRaReceiverManager() {
}

void LoRaReceiverManager::writeRegister(uint8_t reg, uint8_t value) {
    digitalWrite(LORA_SS_PIN, LOW);
    SPI.transfer(reg | 0x80);
    SPI.transfer(value);
    digitalWrite(LORA_SS_PIN, HIGH);
}

uint8_t LoRaReceiverManager::readRegister(uint8_t reg) {
    digitalWrite(LORA_SS_PIN, LOW);
    SPI.transfer(reg & 0x7F);
    uint8_t value = SPI.transfer(0x00);
    digitalWrite(LORA_SS_PIN, HIGH);
    return value;
}

bool LoRaReceiverManager::init() {
    pinMode(LORA_SS_PIN, OUTPUT);
    digitalWrite(LORA_SS_PIN, HIGH);
    pinMode(LORA_RST_PIN, OUTPUT);

    digitalWrite(LORA_RST_PIN, LOW);
    delay(10);
    digitalWrite(LORA_RST_PIN, HIGH);
    delay(10);

    SPI.begin();

    if (readRegister(0x42) != 0x12) {
        return false;
    }

    writeRegister(REG_OP_MODE, MODE_LONG_RANGE_MODE | MODE_SLEEP);

    writeRegister(REG_FRF_MSB, 0x6C);
    writeRegister(REG_FRF_MID, 0x40);
    writeRegister(REG_FRF_LSB, 0x00);

    writeRegister(REG_FIFO_RX_BASE_ADDR, 0x00);
    writeRegister(REG_MODEM_CONFIG_1, 0x72);
    writeRegister(REG_MODEM_CONFIG_2, 0x74);

    writeRegister(REG_OP_MODE, MODE_LONG_RANGE_MODE | MODE_RX_CONTINUOUS);
    return true;
}

bool LoRaReceiverManager::receivePacket(TrackerPacket &packet) {
    uint8_t irqFlags = readRegister(REG_IRQ_FLAGS);

    // check if rx_done flag is raised
    if (irqFlags & 0x40) {
        writeRegister(REG_IRQ_FLAGS, 0x40); // clear flag

        uint8_t numBytes = readRegister(REG_RX_NB_BYTES);
        if (numBytes == sizeof(TrackerPacket)) {
            writeRegister(REG_FIFO_ADDR_PTR, readRegister(0x10)); // 0x10 is regfiforxcurrentaddr

            uint8_t *bytePtr = (uint8_t *)&packet;
            digitalWrite(LORA_SS_PIN, LOW);
            SPI.transfer(REG_FIFO);
            for (uint16_t i = 0; i < sizeof(TrackerPacket); i++) {
                bytePtr[i] = SPI.transfer(0x00);
            }
            digitalWrite(LORA_SS_PIN, HIGH);
            return true;
        }
    }
    return false;
}