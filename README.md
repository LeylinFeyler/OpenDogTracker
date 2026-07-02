# OpenDog Tracker

OpenDog Tracker is a modular, lightweight hardware and firmware ecosystem designed for long-range pet tracking. Built on top of the ESP32-C3 microcontroller and LoRa (SX1278) radio communication, the system operates completely independently of cellular networks or commercial cloud infrastructure.

The project repository handles firmware for two distinct hardware units:
* **The Collar (Transmitter):** A compact, battery-powered node attached to the pet.
* **The Receiver (Handheld):** A portable locator with an OLED display that shows the distance and direction to the pet.

---

## Technical Highlights

* **Zero Heavy Libraries:** To minimize flash footprint and optimize performance, peripheral drivers (such as the SX1278 LoRa configuration via SPI registers and the GPS NMEA sentence parser) are implemented from scratch.
* **Multi-Target Environment:** Managed via a single PlatformIO configuration file with strict build filters to eliminate compilation and linker conflicts.
* **Data Integrity:** Geodesic coordinates and system states are protected by a custom inline CRC16-CCITT implementation.
* **Power Optimization:** The collar utilizes an aggressive power-saving routine, putting the MCU and radio module into deep sleep states between transmission cycles.

---

## Hardware Architecture & Pinout Mapping

Both devices are based on the **ESP32-C3 SuperMini** development board. Below are the precise peripheral interconnections used in the firmware configurations.

### 1. Collar Board (Transmitter)
| Peripheral | Component | ESP32-C3 Pin | Interface / Notes |
| :--- | :--- | :--- | :--- |
| **MCU** | ESP32-C3 SuperMini | — | Core Processor |
| **LoRa Module** | Ai-Thinker Ra-02 | GPIO 7 (NSS), GPIO 10 (RST), GPIO 6 (DIO0) | SPI Interface |
| **GPS Module** | TBS M10N (u-blox) | GPIO 2 (RX), GPIO 3 (TX) | HardwareSerial (UART1) |
| **Battery Monitor**| Custom Voltage Divider| GPIO 1 (ADC) | 1:1 resistor divider to analog pin |
| **Indicators** | Active Buzzer / LED | GPIO 4 (Buzzer), GPIO 5 (Status LED) | Direct GPIO control |

### 2. Receiver Board (Handheld Locator)
| Peripheral | Component | ESP32-C3 Pin | Interface / Notes |
| :--- | :--- | :--- | :--- |
| **MCU** | ESP32-C3 SuperMini | — | Core Processor |
| **LoRa Module** | Ai-Thinker Ra-02 | GPIO 7 (NSS), GPIO 10 (RST), GPIO 6 (DIO0) | SPI Interface |
| **GPS Module** | TBS M10N (u-blox) | GPIO 2 (RX), GPIO 3 (TX) | HardwareSerial (UART1) |
| **Display** | 0.96" SSD1306 OLED | GPIO 0 (SDA), GPIO 1 (SCL) | I2C Interface |
| **Buttons** | Tactile Switches | GPIO 4 (UP), GPIO 5 (DOWN) | Menu navigation |
| **Audio** | Active Buzzer | GPIO 8 | Sound notifications |

---

## Repository Map

```text
OpenDogTracker
├── docs/               # Technical notes, math explanations, and logs
├── hardware/           # Hardware design assets
│   ├── BOM/            # OpenDog_Tracker_BOM.csv (Component list)
│   ├── datasheets/     # Official PDF manuals and chip documentation
│   ├── pinout/         # Graphical pinout cheat-sheets
│   └── schematic/      # Circuit reference schematics
├── lib/                # Modular hardware abstraction layers
│   ├── collar_lib/     # Drivers for GPS, LoRa Tx, and Power management
│   ├── common/         # Shared Protocol.h and CRC16 algorithms
│   └── receiver_lib/   # Drivers for SSD1306 OLED and LoRa Rx
├── src/                # Code entry points
│   ├── collar/         # main.cpp for the dog collar unit
│   └── receiver/       # main.cpp for the handheld locator unit
└── platformio.ini      # Unified toolchain configuration file
```

---

## Data Protocol & Frame Structure

To maximize transmission range and minimize airtime, telemetry is serialized into a raw, byte-aligned binary structure (`__attribute__((packed))`).

```cpp
struct TrackerPacket {
    uint8_t  header[2];    // fixed signature: {'O', 'D'}
    uint8_t  version;      // protocol version control
    uint32_t deviceId;     // unique transmitter id
    uint8_t  packetType;   // telemetry, heartbeat, or alert flags
    double   latitude;     // 64-bit floating point coordinate
    double   longitude;    // 64-bit floating point coordinate
    float    altitude;     // altitude in meters
    float    speed;        // speed in km/h
    float    heading;      // movement direction angle
    uint8_t  satellites;   // tracked gnss satellites count
    uint8_t  batteryPct;   // calculated battery level (0-100%)
    uint16_t flags;        // system status bitmask (e.g., GPS Fix valid)
    uint32_t timestamp;    // relative uptime counter
    uint16_t crc;          // 16-bit CRC-CCITT verification field
};
```

*Packets with mismatched CRC values are automatically rejected by the receiver's firmware before parsing.*

---

## Computational Logic (Receiver Side)

When a valid packet arrives from the collar, the receiver checks its own onboard GNSS module. If a valid fix is present, it processes the coordinate pairs through two main mathematical operations:

1. **Distance Estimation:** Solved using the *Haversine formula* to calculate the shortest geodesic distance over the earth's surface.
2. **True Bearing Calculation:** Derived via arc-tangent mapping to compute the relative vector angle from the user to the pet relative to true North.

This data is updated in real-time and rendered as a metric distance and a physical directional arrow on the OLED screen.

---

## Firmware Compilation

The project uses the **PlatformIO** ecosystem. Build targets are decoupled through source filtering flags, sharing common environmental parameters but compiling independent binaries.

To compile or upload the code, use the PlatformIO IDE task menu or run the following CLI commands:

```bash
# Compile the Collar firmware profile
pio run -e collar

# Upload the Collar firmware profile
pio run -t upload -e collar

# Compile the Receiver firmware profile
pio run -e receiver

# Upload the Receiver firmware profile
pio run -t upload -e receiver
```

---

## Project Roadmap

* [x] Firmware baseline design and validation
* [x] Multi-target build toolchain configuration
* [x] Bare-metal drivers optimization (LoRa, NMEA)
* [ ] Schematic design in KiCad (Phase 3)
* [ ] Custom 2-layer PCB layout routing
* [ ] Enclosure prototyping and 3D printing
* [ ] Real-world range and battery life optimization field tests
