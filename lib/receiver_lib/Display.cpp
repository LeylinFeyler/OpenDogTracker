#include "Display.h"
#include "ConfigReceiver.h"
#include <Wire.h>

DisplayManager::DisplayManager() : display(128, 64, &Wire, -1) {
}

bool DisplayManager::init() {
    // custom i2c initialization for esp32-c3 supermini pins
    Wire.begin(OLED_SDA_PIN, OLED_SCL_PIN);

    if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        return false;
    }

    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.display();
    return true;
}

void DisplayManager::showMessage(const char *message) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(0, 20);
    display.print(message);
    display.display();
}

void DisplayManager::drawArrow(int cx, int cy, int r, float angle) {
    // converts degrees to radians and shifts coordinate system to point north up
    float rad = (angle - 90.0f) * 3.14159f / 180.0f;

    int xEnd = cx + r * cos(rad);
    int yEnd = cy + r * sin(rad);

    display.drawLine(cx, cy, xEnd, yEnd, SSD1306_WHITE);
    display.drawCircle(xEnd, yEnd, 2, SSD1306_WHITE);
}

void DisplayManager::updateScreen(double distance, float bearing, uint8_t dogSat, uint8_t dogBat,
                                  uint8_t mySat, bool hasFix) {
    display.clearDisplay();

    // status bar
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.printf("D:%d%% S:%d", dogBat, dogSat);
    display.setCursor(80, 0);
    display.printf("MY S:%d", mySat);
    display.drawLine(0, 10, 127, 10, SSD1306_WHITE);

    // navigation info
    if (!hasFix) {
        display.setCursor(0, 30);
        display.print("Waiting for MY GPS...");
    } else {
        display.setTextSize(2);
        display.setCursor(0, 20);
        if (distance >= 1000.0) {
            display.printf("%.2f km", distance / 1000.0);
        } else {
            display.printf("%.0f m", distance);
        }

        display.setTextSize(1);
        display.setCursor(0, 45);
        display.printf("BRG: %.1f deg", bearing);

        // render directional navigation compass widget
        drawArrow(100, 38, 18, bearing);
    }

    display.display();
}