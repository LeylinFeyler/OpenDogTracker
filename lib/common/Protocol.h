#ifndef PROTOCOL_H
#define PROTOCOL_H

#include <stdint.h>

#define PROTOCOL_VERSION 0x01
#define DEVICE_ID 0x444F4731

enum PacketType : uint8_t {
    PACKET_HEARTBEAT = 0x01,
    PACKET_POSITION  = 0x02,
    PACKET_BATTERY   = 0x03,
    PACKET_BUZZER    = 0x04
};

struct __attribute__((packed)) TrackerPacket {
    uint8_t header[2];
    uint8_t version;
    uint32_t deviceId;
    uint8_t packetType;
    double latitude;
    double longitude;
    float altitude;
    float speed;
    float heading;
    uint8_t satellites;
    uint8_t batteryPct;
    uint16_t flags;
    uint32_t timestamp;
    uint16_t crc;
};

// crc16-ccitt calculation with 0x1021 polynom
inline uint16_t calculateCRC16(const uint8_t *data, uint16_t length) {
    uint16_t crc = 0xFFFF;
    for (uint16_t i = 0; i < length; i++) {
        crc ^= (uint16_t)data[i] << 8;
        for (uint8_t bit = 0; bit < 8; bit++) {
            if (crc & 0x8000) {
                crc = (crc << 1) ^ 0x1021;
            } else {
                crc <<= 1;
            }
        }
    }
    return crc;
}

#endif