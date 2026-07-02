#include "../collar_lib/GPS.h"
#include "ConfigReceiver.h"
#include "Display.h"
#include "LoRaReceiver.h"
#include "Protocol.h"
#include <Arduino.h>

GPSManager myGps;
LoRaReceiverManager lora;
DisplayManager disp;

// haversine formula to compute geodesic distance between points
double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    double r    = 6371000.0; // earth radius in meters
    double dLat = (lat2 - lat1) * 3.14159 / 180.0;
    double dLon = (lon2 - lon1) * 3.14159 / 180.0;

    double a = sin(dLat / 2) * sin(dLat / 2) + cos(lat1 * 3.14159 / 180.0) *
                                                   cos(lat2 * 3.14159 / 180.0) * sin(dLon / 2) *
                                                   sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return r * c;
}

// computes bearing direction angle relative to true north
float calculateBearing(double lat1, double lon1, double lat2, double lon2) {
    double lat1Rad = lat1 * 3.14159 / 180.0;
    double lat2Rad = lat2 * 3.14159 / 180.0;
    double dLon    = (lon2 - lon1) * 3.14159 / 180.0;

    double y = sin(dLon) * cos(lat2Rad);
    double x = cos(lat1Rad) * sin(lat2Rad) - sin(lat1Rad) * cos(lat2Rad) * cos(dLon);

    float bearing = atan2(y, x) * 180.0 / 3.14159;
    if (bearing < 0) {
        bearing += 360.0f;
    }
    return bearing;
}

void setup() {
    Serial.begin(115200);

    myGps.init();

    if (!disp.init()) {
        Serial.println("Display Failed!");
    }
    disp.showMessage("Booting OpenDog...");

    if (!lora.init()) {
        disp.showMessage("LoRa Init Error!");
        while (1)
            ;
    }

    disp.showMessage("Waiting for packet...");
}

void loop() {
    myGps.update(); // read incoming data from receiver's onboard gps

    TrackerPacket receivedPacket;
    if (lora.receivePacket(receivedPacket)) {

        // validating payload boundaries using common crc module
        uint16_t calculatedCrc =
            calculateCRC16((uint8_t *)&receivedPacket, sizeof(TrackerPacket) - 2);

        if (calculatedCrc == receivedPacket.crc) {
            Serial.println("Valid packet received!");

            double distance = 0.0;
            float bearing   = 0.0;

            if (myGps.hasFix()) {
                distance = calculateDistance(myGps.getLatitude(), myGps.getLongitude(),
                                             receivedPacket.latitude, receivedPacket.longitude);
                bearing  = calculateBearing(myGps.getLatitude(), myGps.getLongitude(),
                                            receivedPacket.latitude, receivedPacket.longitude);
            }

            disp.updateScreen(distance, bearing, receivedPacket.satellites,
                              receivedPacket.batteryPct, myGps.getSatellites(), myGps.hasFix());
        } else {
            Serial.println("CRC Error, packet dropped.");
        }
    }
}