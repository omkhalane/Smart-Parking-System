# ParkSense — Smart Parking System

A two-bay IoT parking dashboard built around an ESP8266 (NodeMCU), an external ultrasonic sensor controller and a lightweight, responsive web interface.

[**Open browser demo**](https://omkhalane.github.io/Smart-Parking-System/) · [Hardware setup](#hardware-setup) · [Source code](firmware/SmartParking/SmartParking.ino)

![Illustrated dashboard preview showing a simulated available bay and occupied bay](assets/dashboard-preview.svg)

> **Demo vs. hardware:** The public website uses clearly labeled simulated data and works without hardware. The ESP8266 serves the same interface on the local network, displaying real readings only when valid sensor frames arrive.

## Features

- Two parking bays, availability counters, illustrated cars and observed parking timers.
- Interactive arrival/departure simulation and session-only activity history.
- Hardware connection instructions and private IPv4 device launcher.
- Offline/no-signal state when sensor data becomes stale.
- Responsive, dependency-free interface with no external image or font requests.

## Architecture

```mermaid
flowchart LR
  A[Two ultrasonic sensors] --> B[External sensor controller]
  B -->|UART 9600 baud| C[ESP8266]
  C -->|Local HTTP /status| D[Device dashboard]
  E[GitHub Pages] --> F[Independent simulation]
```

The original firmware receives serial status messages; it does not directly read ultrasonic sensor pins. Sensor-controller firmware and its specific wiring are not present in the original project.

## Hardware setup

1. Install Arduino IDE and the ESP8266 board package, then select your actual NodeMCU/ESP8266 board.
2. Copy `firmware/SmartParking/config.example.h` to `firmware/SmartParking/config.h` and set your 2.4 GHz Wi-Fi credentials. Never commit this local file.
3. Open `firmware/SmartParking/SmartParking.ino` and upload it.
4. Connect the external controller UART TX to ESP8266 RX with a shared ground. ESP8266 GPIO uses **3.3 V logic**; use appropriate level shifting for 5 V signals. Do not connect 5 V HC-SR04 echo directly to an ESP8266 GPIO. Avoid contention with the board's USB serial transmitter; disconnect the external TX during flashing, and check your board's UART wiring.
5. Configure the sensor controller to send a newline-terminated message at 9600 baud at least once per second, for example:

   ```text
   S1:Empty;S2:Occupied
   S1:Occupied;S2:Empty
   ```

   Only exact `Empty` and `Occupied` values are accepted. Readings expire after five seconds. A serial terminal can also send these frames for a bench test.
6. Read the ESP8266 IP address from the serial monitor, join the same trusted Wi-Fi network, and open `http://DEVICE_IP/` or use **Connect hardware** in the public demo. Do not expose the unauthenticated device HTTP server to the internet.

The device's `GET /status` returns JSON such as `{"slot1":"Empty","slot2":"Occupied"}`; unavailable data returns `Unknown`. Public HTTPS cannot reliably fetch local HTTP endpoints, so the demo opens the device dashboard directly rather than pretending to connect.

## Run the demo locally

Open `index.html` in a browser, or serve the repository with `python3 -m http.server 8000` and visit `http://localhost:8000`. Click the simulation buttons to test counters, timers and completed sessions.

## Repository layout

| Path | Purpose |
| --- | --- |
| `index.html` | Public, standalone simulation |
| `assets/dashboard-preview.svg` | Original illustrated interface preview |
| `firmware/SmartParking/` | ESP8266 sketch, embedded dashboard and local config template |
| `scripts/sync-dashboard.py` | Regenerate embedded dashboard from public HTML |
| `.github/workflows/pages.yml` | GitHub Pages deployment |

After editing the HTML, run `python3 scripts/sync-dashboard.py` before uploading firmware. To publish the demo, select **Settings → Pages → Source → GitHub Actions** and run the Pages workflow if needed.

## Limitations

Parking duration begins when the browser first observes occupancy; it is not an authoritative arrival timestamp. History is session-only and does not identify vehicles. The dashboard is a prototype, not a booking, payment, or access-control system. Physical sensor integration requires on-device testing.

**Security:** The legacy sketch contained hardcoded Wi-Fi credentials. They have been removed from the current version; rotate the original credentials because prior Git history may still contain them.
