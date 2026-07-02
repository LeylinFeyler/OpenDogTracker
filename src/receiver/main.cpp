#include <Arduino.h>

#include "../lib/receiver_lib/ConfigReceiver.h"
#include "../lib/receiver_lib/Display.h"

Display display;

void setup() {
    Serial.begin(115200);

    display.begin();

    display.printLine("OpenDog Tracker");
    display.printLine("Receiver");
    display.printLine("Waiting...");
}

void loop() {
    display.update();

    delay(1000);
}