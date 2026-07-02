#include "LoRaCollar.h"
#include "ConfigCollar.h"
#include <SPI.h>

#define REG_FIFO 0x00
#define REG_OP_MODE 0x01
#define REG_FRF_MSB 0x06
#define REG_FRF_MID 0x07
#define REG_FRF_LSB 0x08
#define REG_PA_CONFIG 0x09
#define REG_FIFO_TX_BASE_ADDR 0x0e
#define REG_FIFO_ADDR_PTR 0x0d
#define REG_IRQ_FLAGS 0x12
#define REG_DIO_MAPPING_1 0x40
#define REG_MODEM_CONFIG_1 0x1d
#define REG_MODEM_CONFIG_2 0x1e

#define MODE_LONG_RANGE_MODE 0x80
#define MODE_SLEEP 0x00
#define MODE_STDBY 0x01
#define MODE_TX 0x03

LoRaManager::LoRaManager() {
}

void LoRaManager::writeRegister(uint8_t reg, uint8_t value) {
    digitalWrite(LORA_SS_PIN, LOW);
    SPI.transfer(reg | 0x80);
    SPI.transfer(value);
    digitalWrite(LORA_SS_PIN, HIGH);
}

uint8_t LoRaManager::readRegister(uint8_t reg) {
    digitalWrite(LORA_SS_PIN, LOW);
    SPI.transfer(reg & 0x7F);
    uint8_t value = SPI.transfer(0x00);
    digitalWrite(LORA_SS_PIN, HIGH);
    return value;
}

bool LoRaManager::init() {
    pinMode(LORA_SS_PIN, OUTPUT);
    digitalWrite(LORA_SS_PIN, HIGH);
    pinMode(LORA_RST_PIN, OUTPUT);

    digitalWrite(LORA_RST_PIN, LOW);
    delay(10);
    digitalWrite(LORA_RST_PIN, HIGH);
    delay(10);

    SPI.begin();

    // 0x42 is regversion, must return 0x12 for sx1276/78
    uint8_t version = readRegister(0x42);
    if (version != 0x12) {
        return false;
    }

    writeRegister(REG_OP_MODE, MODE_LONG_RANGE_MODE | MODE_SLEEP);

    // frequency steps calculation for 433mhz
    writeRegister(REG_FRF_MSB, 0x6C);
    writeRegister(REG_FRF_MID, 0x40);
    writeRegister(REG_FRF_LSB, 0x00);

    writeRegister(REG_FIFO_TX_BASE_ADDR, 0x00);
    // enabling pa_boost pin for maximum output power
    writeRegister(REG_PA_CONFIG, 0x8F);

    // configuration: bw=125khz, cr=4/5, sf=7
    writeRegister(REG_MODEM_CONFIG_1, 0x72);
    writeRegister(REG_MODEM_CONFIG_2, 0x74);

    writeRegister(REG_OP_MODE, MODE_LONG_RANGE_MODE | MODE_STDBY);
    return true;
}

void LoRaManager::sendPacket(TrackerPacket &packet) {
    writeRegister(REG_OP_MODE, MODE_LONG_RANGE_MODE | MODE_STDBY);
    writeRegister(REG_FIFO_ADDR_PTR, 0x00);

    uint8_t *bytePtr = (uint8_t *)&packet;
    digitalWrite(LORA_SS_PIN, LOW);
    SPI.transfer(REG_FIFO | 0x80);
    for (uint16_t i = 0; i < sizeof(TrackerPacket); i++) {
        SPI.transfer(bytePtr[i]);
    }
    digitalWrite(LORA_SS_PIN, HIGH);

    writeRegister(REG_OP_MODE, MODE_LONG_RANGE_MODE | MODE_TX);

    // blocks until tx_done flag is raised
    while ((readRegister(REG_IRQ_FLAGS) & 0x08) == 0) {
        delay(1);
    }
    writeRegister(REG_IRQ_FLAGS, 0x08);
}

void LoRaManager::setSleepMode() {
    writeRegister(REG_OP_MODE, MODE_LONG_RANGE_MODE | MODE_SLEEP);
}