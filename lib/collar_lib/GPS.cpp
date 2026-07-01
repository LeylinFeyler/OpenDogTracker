#include "GPS.h"
#include "ConfigCollar.h"

// using uart1 to avoid conflicts with usb serial
HardwareSerial GPSSerial(1);

GPSManager::GPSManager() {
}

void GPSManager::init() {
    GPSSerial.begin(9600, SERIAL_8N1, GPS_RX_PIN, GPS_TX_PIN);
    nmeaBuffer.reserve(128);
}

bool GPSManager::update() {
    bool newFixReceived = false;
    while (GPSSerial.available()) {
        char c = GPSSerial.read();
        if (c == '\n' || c == '\r') {
            if (nmeaBuffer.startsWith("$")) {
                parseNMEA(nmeaBuffer);
                // rmc sentence indicates terminal data block for current second
                if (fixValid &&
                    (nmeaBuffer.startsWith("$GNRMC") || nmeaBuffer.startsWith("$GPRMC"))) {
                    newFixReceived = true;
                }
            }
            nmeaBuffer = "";
        } else if (nmeaBuffer.length() < 120) {
            nmeaBuffer += c;
        }
    }
    return newFixReceived;
}

void GPSManager::parseNMEA(const String &sentence) {
    if (sentence.startsWith("$GNRMC") || sentence.startsWith("$GPRMC")) {
        parseRMC(sentence);
    } else if (sentence.startsWith("$GNGGA") || sentence.startsWith("$GPGGA")) {
        parseGGA(sentence);
    }
}

// splits nmea string by commas manually without heavy library tokens
String getField(const String &v, int fieldIndex) {
    int count      = 0;
    int tokenStart = 0;
    for (int i = 0; i < v.length(); i++) {
        if (v.charAt(i) == ',') {
            if (count == fieldIndex) {
                return v.substring(tokenStart, i);
            }
            tokenStart = i + 1;
            count++;
        }
    }
    return "";
}

void GPSManager::parseRMC(const String &sentence) {
    String status = getField(sentence, 2);
    if (status == "A") {
        fixValid = true;

        // converts ddmm.mmmm to decimal degrees
        String rawLat = getField(sentence, 3);
        String ns     = getField(sentence, 4);
        if (rawLat.length() > 4) {
            double deg = rawLat.substring(0, 2).toDouble();
            double min = rawLat.substring(2).toDouble();
            latitude   = deg + (min / 60.0);
            if (ns == "S") {
                latitude = -latitude;
            }
        }

        String rawLon = getField(sentence, 5);
        String ew     = getField(sentence, 6);
        if (rawLon.length() > 5) {
            double deg = rawLon.substring(0, 3).toDouble();
            double min = rawLon.substring(3).toDouble();
            longitude  = deg + (min / 60.0);
            if (ew == "W") {
                longitude = -longitude;
            }
        }

        // converts knots to km/h
        speed   = getField(sentence, 7).toFloat() * 1.852f;
        heading = getField(sentence, 8).toFloat();
    } else {
        fixValid = false;
    }
}

void GPSManager::parseGGA(const String &sentence) {
    String fixQual = getField(sentence, 6);
    if (fixQual != "0") {
        satellites = getField(sentence, 7).toInt();
        altitude   = getField(sentence, 9).toFloat();
    }
}