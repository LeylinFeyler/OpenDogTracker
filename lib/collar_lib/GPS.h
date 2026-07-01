#ifndef GPS_H
#define GPS_H

#include <Arduino.h>

class GPSManager {
  public:
    GPSManager();
    void init();
    bool update();

    double getLatitude() const {
        return latitude;
    }
    double getLongitude() const {
        return longitude;
    }
    float getAltitude() const {
        return altitude;
    }
    float getSpeed() const {
        return speed;
    }
    float getHeading() const {
        return heading;
    }
    uint8_t getSatellites() const {
        return satellites;
    }
    bool hasFix() const {
        return fixValid;
    }

  private:
    double latitude    = 0.0;
    double longitude   = 0.0;
    float altitude     = 0.0;
    float speed        = 0.0;
    float heading      = 0.0;
    uint8_t satellites = 0;
    bool fixValid      = false;

    String nmeaBuffer;
    void parseNMEA(const String &sentence);
    void parseRMC(const String &sentence);
    void parseGGA(const String &sentence);
};

#endif