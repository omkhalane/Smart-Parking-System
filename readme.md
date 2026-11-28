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

The supplied reference build uses an Arduino Uno R3 as the external sensor controller. Both controller and ESP8266 sketches are included.

## Hardware setup

![Wiring diagram for two HC-SR04 sensors, Arduino Uno and ESP8266](assets/hardware-wiring.svg)

**[Complete hardware setup guide →](docs/HARDWARE.md)** — component list, pin-by-pin wiring, voltage divider, flashing instructions, calibration, bench tests and troubleshooting.

Required: Arduino Uno R3, NodeMCU ESP8266, 2× HC-SR04, 1 kΩ + 2 kΩ resistors, jumper wires, breadboard and USB power. Upload [the sensor controller](firmware/SensorController/SensorController.ino) and [the ESP8266 dashboard](firmware/SmartParking/SmartParking.ino). Configure local Wi-Fi credentials and connect the Uno D8 TX to NodeMCU D5 (GPIO14) through the divider. Never connect 5 V signals directly to ESP8266 inputs.

## Run the demo locally

Open `index.html` in a browser, or serve the repository with `python3 -m http.server 8000` and visit `http://localhost:8000`. Click the simulation buttons to test counters, timers and completed sessions.

## Repository layout

| Path | Purpose |
| --- | --- |
| `index.html` | Public, standalone simulation |
| `assets/dashboard-preview.svg` | Original illustrated interface preview |
| `docs/HARDWARE.md` | Complete build, wiring and calibration guide |
| `assets/hardware-wiring.svg` | Pin-level circuit reference |
| `firmware/SensorController/` | Uno two-sensor controller |
| `firmware/SmartParking/` | ESP8266 sketch, embedded dashboard and local config template |
| `scripts/sync-dashboard.py` | Regenerate embedded dashboard from public HTML |
| `.github/workflows/pages.yml` | GitHub Pages deployment |

After editing the HTML, run `python3 scripts/sync-dashboard.py` before uploading firmware. To publish the demo, select **Settings → Pages → Source → GitHub Actions** and run the Pages workflow if needed.

## Limitations

Parking duration begins when the browser first observes occupancy; it is not an authoritative arrival timestamp. History is session-only and does not identify vehicles. The dashboard is a prototype, not a booking, payment, or access-control system. Physical sensor integration requires on-device testing.

**Security:** The legacy sketch contained hardcoded Wi-Fi credentials. They have been removed from the current version; rotate the original credentials because prior Git history may still contain them.
