#include <Arduino.h>

#include "../lib/collar_lib/ConfigCollar.h"
#include "../lib/collar_lib/GPS.h"
#include "../lib/collar_lib/Power.h"

GPS gps;
Power power;

void setup() {
    Serial.begin(115200);

    power.begin();

    gps.begin();

    Serial.println("OpenDog Tracker Collar");
    Serial.println("Initializing...");
}

void loop() {
    gps.update();

    if (gps.hasFix()) {
        Serial.println("GPS Fix acquired");
    } else {
        Serial.println("Waiting for GPS...");
    }

    delay(1000);
}