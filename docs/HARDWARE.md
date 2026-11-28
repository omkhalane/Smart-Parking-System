# Hardware setup — ParkSense

![Pin-level wiring diagram](../assets/hardware-wiring.svg)

This is the proposed reference build for the supplied firmware: an Arduino Uno R3 reads two classic 5 V HC-SR04 modules and sends slot states to the NodeMCU ESP8266. The ESP8266 serves the dashboard. The original repository had no sensor-controller sketch or documented wiring; this is a new reference implementation, not a claim about the original physical prototype.

## 1. Components

| Quantity | Component | Purpose |
| --- | --- | --- |
| 1 | Arduino Uno R3 (ATmega328P, 5 V logic) | Distance sensing |
| 1 | NodeMCU ESP8266 development board | Wi-Fi and dashboard |
| 2 | HC-SR04 ultrasonic sensor modules | One per bay |
| 1 each | 1 kΩ and 2 kΩ resistors (preferably 1%) | UART voltage divider |
| 1 | Breadboard | Connections |
| As needed | Jumper wires | Signals, power and ground |
| 2 | Data-capable USB cables and suitable USB power | Flash and power each board |
| 1 | 2.4 GHz Wi-Fi network | Local web access |
| Optional | Ruler, multimeter, model cars and mounting frame | Calibration and testing |

## 2. Wiring (power disconnected)

| From | To |
| --- | --- |
| Bay 1 HC-SR04 VCC | Uno 5V |
| Bay 1 TRIG | Uno D2 |
| Bay 1 ECHO | Uno D3 |
| Bay 1 GND | Uno GND |
| Bay 2 HC-SR04 VCC | Uno 5V |
| Bay 2 TRIG | Uno D4 |
| Bay 2 ECHO | Uno D5 |
| Bay 2 GND | Uno GND |
| Uno D8 (software UART TX) | R1 (1 kΩ), then divider junction |
| Divider junction | NodeMCU D5 / GPIO14 (software UART RX) |
| Divider junction | R2 (2 kΩ), then common GND |
| Uno GND | NodeMCU GND |

```text
Uno D8 (5 V TX) --- 1 kΩ ---+--- NodeMCU D5 (GPIO14 RX)
                            |
                           2 kΩ
                            |
Common GND -----------------+--- NodeMCU GND
```

The nominal divider output is 5 × 2/(1+2) ≈ 3.33 V. Measure the idle signal before connecting the ESP8266. A suitable 5 V-to-3.3 V logic-level translator can be used instead. Do not connect 5 V signals directly to the ESP8266. Keep Uno D9 disconnected (unused software RX). Power both boards separately via USB; share ground only, not the two 5 V power rails. Verify board labels and sensor pin order on your actual modules. Keep signal wires short.

## 3. Install and flash

1. Install [Arduino IDE](https://www.arduino.cc/en/software). In Boards Manager install Arduino AVR Boards, select **Arduino Uno**, choose its USB port, and open [SensorController.ino](../firmware/SensorController/SensorController.ino). Upload.
2. In Arduino IDE Preferences add the ESP8266 Boards Manager URL: `https://arduino.esp8266.com/stable/package_esp8266com_index.json`. Install **esp8266 by ESP8266 Community** (3.1.2 reference), select **NodeMCU 1.0 (ESP-12E Module)** and the correct port. The ESP8266 core includes its compatible SoftwareSerial library; do not install the AVR library for the ESP8266.
3. Copy [config.example.h](../firmware/SmartParking/config.example.h) to `firmware/SmartParking/config.h`. Set `WIFI_SSID` and `WIFI_PASSWORD`, keep `SENSOR_RX_GPIO 14`. Do not commit credentials.
4. Open [SmartParking.ino](../firmware/SmartParking/SmartParking.ino) and upload. Both sketches use 9600 baud. The ESP8266 USB serial port remains available for diagnostics.
5. With power off, finish the wiring, then power the boards via USB. Open the Uno serial monitor at 9600 baud to inspect measured distances. Open the ESP8266 serial monitor at 9600 baud and reset the board to see its IP address when connected.

## 4. Mount and calibrate

Mount each sensor so it faces a surface within its usable range when the bay is empty and detects a closer object when occupied. Avoid pointing sensors at one another, soft/angled surfaces and obstructed sightlines. The initial 15 cm threshold is for a small tabletop model, not a full-size car park. Measure empty and occupied distances on each bay and edit the two `OCCUPIED_CM` values in the Uno sketch accordingly. A 3 cm hysteresis band and three consecutive classifications reduce flicker. Measurements are staggered by at least 65 ms to reduce cross-talk. Missing/out-of-range echoes report Unknown, not Empty. Reflash after changing thresholds.

## 5. Open the website

Connect your phone/laptop to the same trusted 2.4 GHz-capable local network. Open `http://DEVICE_IP/` using the address printed by the ESP8266. Alternatively use **Connect hardware** in the [public demo](https://omkhalane.github.io/Smart-Parking-System/), enter the device's private IPv4 address and open its own dashboard. The public demo is always simulated; it does not remotely access your device. Never expose the unauthenticated HTTP server to the public internet.

The Uno transmits newline-terminated frames (9600 baud, 8N1):
```text
S1:Empty;S2:Occupied
S1:Unknown;S2:Empty
```
The ESP8266 exposes `GET /status` as JSON and expires stale frames after five seconds. The UI displays unknown sensors and suppresses unreliable aggregate totals. Parking time is browser-observed and history is session-only.

## 6. Test checklist

| Test | Expected result |
| --- | --- |
| Both sensors face a valid distant reference surface | Two available bays |
| Move an object closer than the configured threshold in Bay 1 | Bay 1 occupied after three readings |
| Remove that object | Bay 1 available; completed session logged if continuously observed |
| Repeat for Bay 2 | Independent status change |
| Unplug one sensor (power off first, then restart) | Affected bay Unknown if no valid echo |
| Disconnect UART link with power off, then restart ESP8266 | Unknown status; no simulated live data |
| Reconnect UART and power both boards | Valid readings resume |
| Open the public demo without hardware | Demo mode remains usable |

### USB-only bench test (no sensor controller)

Set `SENSOR_RX_GPIO 3` in local config and reflash ESP8266. Disconnect any external UART wire from RX0. Open its serial monitor at 9600 baud, choose newline ending, and send `S1:Empty;S2:Occupied` repeatedly (at least once every five seconds). Open the device dashboard in a browser. Restore GPIO14 and reflash for the actual sensor build. This checks the dashboard protocol, not physical sensors.

## 7. Troubleshooting

| Symptom | Check |
| --- | --- |
| ESP8266 cannot join Wi-Fi | Correct SSID/password, 2.4 GHz enabled, stable USB supply; reset and inspect serial monitor |
| Device IP does not open | Same local network, correct IP, HTTP not HTTPS, client isolation disabled on trusted network |
| Both sensors Unknown | Check Uno power, common ground, D8-to-D5 divider, UART baud, and ESP config |
| One sensor Unknown | Check its VCC/GND, TRIG/ECHO wiring, reference surface and range |
| Slot flickers | Recalibrate thresholds, secure sensors, separate acoustic paths |
| Upload fails | Select the correct board and port; use data USB cable; close serial monitor |
| Browser demo shows simulated data | Expected; open the device's local address for hardware mode |

## References

- [HC-SR04 datasheet](https://content.arduino.cc/assets/HCSR04.pdf)
- [ESP8266 Arduino Core board documentation](https://arduino-esp8266.readthedocs.io/en/3.1.2/boards.html)
- [ESP8266 software serial library](https://github.com/plerup/espsoftwareserial)
- [Arduino SoftwareSerial reference](https://docs.arduino.cc/learn/built-in-libraries/software-serial/)

**Verification:** The design and code are provided for bench testing; physical wiring, sensor calibration and real-world performance have not yet been verified.
