#include "Power.h"
#include "ConfigCollar.h"

PowerManager::PowerManager() {
}

void PowerManager::init() {
    pinMode(BATTERY_ADC_PIN, INPUT);
    pinMode(STATUS_LED_PIN, OUTPUT);
    pinMode(BUZZER_PIN, OUTPUT);

    digitalWrite(STATUS_LED_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);
}

uint8_t PowerManager::getBatteryPercentage() {
    int raw = analogRead(BATTERY_ADC_PIN);
    // assumes 1:1 voltage divider connected to adc pin
    float voltage = (raw / 4095.0f) * 3.3f * 2.0f;

    if (voltage >= 4.2f) {
        return 100;
    }
    if (voltage <= 3.4f) {
        return 0;
    }
    return (uint8_t)((voltage - 3.4f) / (4.2f - 3.4f) * 100.0f);
}

void PowerManager::enterDeepSleep(uint32_t seconds) {
    digitalWrite(STATUS_LED_PIN, LOW);
    esp_deep_sleep_start();
}