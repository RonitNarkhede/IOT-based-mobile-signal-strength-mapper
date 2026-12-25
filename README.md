# IOT-based-mobile-signal-strength-mapper

**Project Based Learning, Second Year (S.E.), Electronics and Telecommunication Engineering, Savitribai Phule Pune University (SPPU), 2019 Pattern**

An ESP32-based handheld monitor that scans for nearby Wi-Fi networks, shows the two strongest on an OLED display, reads the current position from a GPS module and sends both to a Blynk IoT dashboard.

## Problem Statement

Wi-Fi coverage varies from place to place, and weak zones are hard to identify without measuring them. This project measures received signal strength (RSSI) on site and reports it together with GPS coordinates, as a basis for coverage surveys.

## Features

- Scans for Wi-Fi networks, including hidden ones
- Shows name and RSSI (dBm) of the two strongest networks
- Four-level signal bar indicator for each
- Reads latitude and longitude from a GPS module
- Sends readings to a Blynk dashboard

## Hardware

| Component | Purpose |
|---|---|
| ESP32 development board | Controller and Wi-Fi radio |
| SSD1306 OLED, 128×64, I²C | Local display |
| UART GPS module, 9600 baud | Position |
| USB cable or battery supply | Power |

## Wiring

| Module pin | ESP32 pin |
|---|---|
| OLED SDA | GPIO 21 |
| OLED SCL | GPIO 22 |
| GPS TX | GPIO 16 (UART1 RX) |
| GPS RX | GPIO 17 (UART1 TX) |
| VCC, GND | Supply as rated for each module, common ground |

The OLED I²C address is `0x3C`.

## System Flow

```
 GPS module ──UART──▶ ┌───────┐ ──I²C──▶ OLED
                      │ ESP32 │
 Nearby APs ──scan──▶ └───────┘ ──Wi-Fi──▶ Blynk dashboard
```

1. Initialise the OLED, GPS UART, Wi-Fi and Blynk.
2. Service Blynk and pass received GPS bytes to the parser.
3. Scan for networks and read the first two results.
4. Update the display and dashboard.
5. Wait 500 ms and repeat.

## Signal Bar Thresholds

| RSSI (dBm) | Bars |
|---|---|
| above -55 | 4 |
| -64 to -55 | 3 |
| -74 to -65 | 2 |
| -84 to -75 | 1 |
| -85 or lower | 0 |

## Blynk Datastreams

| Virtual pin | Data |
|---|---|
| V0 | RSSI of network 1 |
| V1 | RSSI of network 2 |
| V2 | SSID of network 1 |
| V3 | SSID of network 2 |
| V4 | Latitude |
| V5 | Longitude |

## Setup

1. Install the Arduino IDE and the ESP32 board package.
2. Install these libraries: **TinyGPSPlus**, **Adafruit GFX**, **Adafruit SSD1306** and **Blynk**.
3. Create a Blynk template with the datastreams listed above.
4. Enter your own template ID, template name, auth token, Wi-Fi name and password in the sketch. Do not commit real credentials.
5. Select your ESP32 board and upload `network_strength_mapper.ino`.
6. Open the Serial Monitor at 115200 baud.
7. Test outdoors, or near a window, to get a GPS fix. The display shows `GPS...` until then.

The device needs the configured Wi-Fi network and the Blynk server at start-up, because `Blynk.begin()` waits for a connection.

## Known Limitations

- The Wi-Fi scan is blocking and takes a few seconds, which delays Blynk and can cause GPS data to be lost.
- If only one network is found, the second shows RSSI 0 and is drawn with four bars.
- The OLED shows only latitude, to two decimal places (about 1 km resolution).
- Readings are not logged as location and signal pairs, and no coverage map is generated.
- A network name is cut to 10 characters on the OLED, and hidden networks appear blank.

## Future Scope

- Asynchronous Wi-Fi scanning with timer-based tasks
- Logging of timestamp, position, SSID and RSSI to an SD card or cloud
- Heat map generation from the logged data
- Offline operation when Blynk is unavailable
- Battery supply and enclosure for field surveys

## Team and Contributions

### Rohit: Team Leader and Embedded Systems Engineer

- Led the team and coordinated project tasks
- Defined the system architecture and selected the components
- Interfaced the ESP32 with the OLED (I²C) and GPS module (UART)
- Developed the firmware for Wi-Fi scanning, RSSI display and GPS parsing
- Integrated the Blynk dashboard
- Carried out testing and debugging of the hardware and firmware
