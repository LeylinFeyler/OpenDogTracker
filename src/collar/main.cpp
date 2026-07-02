#include "ConfigCollar.h"
#include "GPS.h"
#include "LoRaCollar.h"
#include "Power.h"
#include "Protocol.h"
#include <Arduino.h>

GPSManager gps;
LoRaManager lora;
PowerManager pwr;

void setup() {
    Serial.begin(115200);

    pwr.init();
    gps.init();

    if (!lora.init()) {
        Serial.println("LoRa Init Failed!");
        for (int i = 0; i < 10; i++) {
            digitalWrite(STATUS_LED_PIN, HIGH);
            delay(50);
            digitalWrite(STATUS_LED_PIN, LOW);
            delay(50);
        }
    }

    digitalWrite(STATUS_LED_PIN, HIGH);
    Serial.println("OpenDog Collar Initialized.");
}

void loop() {
    unsigned long startTime = millis();

    // loops for 5s max waiting for a valid gps sync
    while (millis() - startTime < 5000) {
        if (gps.update()) {
            if (gps.hasFix()) {
                break;
            }
        }
        delay(1);
    }

    TrackerPacket packet;
    packet.header[0]  = 'O';
    packet.header[1]  = 'D';
    packet.version    = PROTOCOL_VERSION;
    packet.deviceId   = DEVICE_ID;
    packet.packetType = PACKET_POSITION;

    packet.latitude   = gps.getLatitude();
    packet.longitude  = gps.getLongitude();
    packet.altitude   = gps.getAltitude();
    packet.speed      = gps.getSpeed();
    packet.heading    = gps.getHeading();
    packet.satellites = gps.getSatellites();

    packet.batteryPct = pwr.getBatteryPercentage();
    packet.flags      = gps.hasFix() ? 0x0001 : 0x0000;
    packet.timestamp  = millis() / 1000;

    // serialization safety length excluding 2 bytes of the crc field itself
    packet.crc = calculateCRC16((uint8_t *)&packet, sizeof(TrackerPacket) - 2);

    lora.sendPacket(packet);
    lora.setSleepMode();

    Serial.println("Packet transmitted. Going to deep sleep...");

    esp_sleep_enable_timer_wakeup(SLEEP_DURATION_SEC * 1000000ULL);
    pwr.enterDeepSleep(SLEEP_DURATION_SEC);
}