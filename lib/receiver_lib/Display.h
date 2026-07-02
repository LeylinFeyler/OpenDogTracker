#ifndef DISPLAY_H
#define DISPLAY_H

#include <Adafruit_SSD1306.h>

class DisplayManager {
  public:
    DisplayManager();
    bool init();
    void updateScreen(double distance, float bearing, uint8_t dogSat, uint8_t dogBat, uint8_t mySat,
                      bool hasFix);
    void showMessage(const char *message);

  private:
    Adafruit_SSD1306 display;
    void drawArrow(int cx, int cy, int r, float angle);
};

#endif