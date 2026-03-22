# ESP32-C3 Skid Steer Rover (with SBUS & Web UI)

Welcome to the ESP32-C3 Skid Steer Rover project! This firmware is designed for a **Seeed Studio XIAO ESP32-C3** to control a skid-steer rover using a **Cytron MDD3A** dual-channel motor driver and a standard **SBUS RC Receiver**.

It features a built-in asynchronous HTTP Web Server that hosts a modern Web Calibration UI.

---

## 📋 Features

- **Direct SBUS Decoding**: Native parsing of standard 100,000 baud 8E2 SBUS frames—utilizing the ESP32's internal hardware inverter.
- **Cytron MDD3A PWM_PWM Control**: Fully utilizes the MDD3A driver in `PWM_PWM` mode for reliable forward and reverse speed control.
- **Skid Steer Mixing**: Automatically mixes Throttle and Steering channel inputs into differential left and right track speeds.
- **Failsafe System**: Safely stops motors if the RC transmitter is lost, disconnected, or the SBUS frames timeout (500ms).
- **Web Interface (mDNS)**: Connects to your home Wi-Fi and provides a gorgeous Dark Mode Web UI to monitor and calibrate channels.

---

## 🔌 Hardware Pinout

This project maps the compact pins of the Seeed XIAO ESP32-C3 to the motor driver and RC receiver.

| XIAO ESP32-C3 | GPIO | Component Connection | Description |
| :--- | :--- | :--- | :--- |
| **D0** | `GPIO 2` | MDD3A **M1A** (PWM) | Motor 1 (Left) PWM Input A |
| **D1** | `GPIO 3` | MDD3A **M1B** (PWM) | Motor 1 (Left) PWM Input B |
| **D2** | `GPIO 4` | MDD3A **M2A** (PWM) | Motor 2 (Right) PWM Input A |
| **D3** | `GPIO 5` | MDD3A **M2B** (PWM) | Motor 2 (Right) PWM Input B |
| **D4** | `GPIO 6` | SBUS Receiver **RX** | Connects to the SBUS signal wire. _No external hardware inverter needed!_ |
| **3V3** | `3.3V`| SBUS / Driver Logic | Power for the SBUS receiver. |
| **GND** | `GND` | Ground | Common Ground |

> **⚠️ NOTE:** The Cytron MDD3A handles up to 3A per channel. Make sure to ground the MDD3A driver directly to the ESP32 and power the motor side of the MDD3A with an appropriate battery (e.g. 2S or 3S LiPo).

---

## 🌐 Web UI & Calibration

The firmware hosts a real-time web dashboard that eliminates the need to hardcode SBUS min/max ranges. 

### How to Access:
1. Ensure the ESP32 connects to the Wi-Fi. (By default, it is configured for `AKR Home`, edit in `main.cpp`).
2. Open a web browser on any device operating on the same network.
3. Navigate to **[http://rover.local](http://rover.local)**.
   *(Alternatively, check the Serial Monitor output at 115200 baud for its assigned IP Address).*

### UI Capabilities:
- **Live Monitoring**: View actual numeric values and graphical progress bars reflecting your transmitter sticks in real time.
- **Channel Calibration**: Adjust the expected Minimum and Maximum pulse widths locally for your specific radio brand (FrSky, RadioMaster, FlySky, etc.). Typically ranges between `200` to `1800`.
- **Invert Controls**: Toggle an inverse reaction to a stick directly via the Web UI so you don't have to fiddle with your radio's complex mixing output.
- **Factory Reset**: An onboard function to safely erase the `Preferences` NVRAM partitions and restore defaults (200 min, 1800 max).

---

## 🛠 Software Architecture

This codebase is managed using **PlatformIO** vs regular Arduino IDE to benefit from modular library dependency management.

- `src/main.cpp`: Core loop. Handles Wi-Fi connection, initializes hardware, continuously parses incoming SBUS arrays to drive `setMotor1` and `setMotor2`.
- `src/index_html.h`: Raw `PROGMEM` string that holds the compressed HTML/JS/CSS frontend.
- **ArduinoJson** (`v7.x`): Used to quickly parse POST payload configurations and format live telemetry endpoints. 
- **Preferences.h**: Built-in ESP32 NVS flash storage to make sure your calibrations are persistently logged across power cycles.

### API Endpoints
If you wish to programmatically pull telemetry:
- `GET /api/sbus`: Retrieve a JSON payload of the live RC stick values: `{"sbus":[998, 1004, 1500, ... ]}`
- `GET /api/config`: Current min, max, invert rules.
- `POST /api/config`: Save new rule boundaries.
- `POST /api/reset`: Factory reset.

---

## 🚀 Getting Started

1. Clone or download this repository.
2. Open the directory within **VSCode** using the **PlatformIO** extension.
3. The necessary `ArduinoJson` library dependency is automatically managed by the `platformio.ini` environment file.
4. Modify `ssid` and `password` variables at the top of `main.cpp` for your home network.
5. Click **Upload** to flash to the Xiao C3.
