# SmartSockets

ESP32 3-channel smart power strip controller using **Arduino IoT Cloud** and **Google Assistant / Google Home** over Wi-Fi.

Each of the three outlets (**Switch 1**, **Switch 2**, **Switch 3**) is controlled independently via the cloud dashboard or voice commands.

## How It Works

```mermaid
flowchart LR
    Voice["Google Assistant / Google Home"] --> Cloud["Arduino IoT Cloud<br/>(Switch1, Switch2, Switch3)"]
    Cloud -->|Wi-Fi| ESP32["ESP32<br/>(esp32:esp32:esp32)"]
    ESP32 --> S1["GPIO 2 · SWITCH_1_PIN · Relay 1"]
    ESP32 --> S2["GPIO 4 · SWITCH_2_PIN · Relay 2"]
    ESP32 --> S3["GPIO 5 · SWITCH_3_PIN · Relay 3"]
```

1. **Cloud / Voice Trigger:** Toggling a switch in **Arduino IoT Cloud** or issuing a voice command in **Google Assistant / Google Home** updates `Switch1`, `Switch2`, or `Switch3` (`CloudLight`).
2. **Wi-Fi Sync:** The ESP32 connects through `WiFiConnectionHandler` and polls `ArduinoCloud.update()` inside `loop()`.
3. **Relay Control:** On any state change (`ON_CHANGE`), the corresponding callback (`onSwitch1Change()`, `onSwitch2Change()`, or `onSwitch3Change()`) calls `setSwitchState()` to set `SWITCH_1_PIN`, `SWITCH_2_PIN`, or `SWITCH_3_PIN` `HIGH`/`LOW` and prints `Switch 1/2/3 ON/OFF` to Serial (`9600` baud).
4. **Outlet Switching:** Each GPIO drives a relay module inside the extension strip to switch its AC socket on or off.

## Hardware & Pin Mapping

Inside the extension strip (`demo.jpeg`), an AC-DC power supply PCB powers an **ESP32** connected to **3 single-channel relay modules** wired to the strip's outlets.

| Switch | Pin Macro | GPIO | Cloud Variable (`CloudLight`) | Callback |
| :--- | :--- | :--- | :--- | :--- |
| Switch 1 | `SWITCH_1_PIN` | `2` | `Switch1` (`READWRITE`, `ON_CHANGE`) | `onSwitch1Change()` |
| Switch 2 | `SWITCH_2_PIN` | `4` | `Switch2` (`READWRITE`, `ON_CHANGE`) | `onSwitch2Change()` |
| Switch 3 | `SWITCH_3_PIN` | `5` | `Switch3` (`READWRITE`, `ON_CHANGE`) | `onSwitch3Change()` |

All switch pins initialize as `OUTPUT` and `LOW` on boot.

> **Safety:** This build switches AC mains inside an extension strip. Disconnect mains power before opening the enclosure and insulate all AC/DC connections properly.

## Files

- `SmartSockets.ino` — `SWITCH_1_PIN`–`SWITCH_3_PIN` definitions, `setSwitchState()` helper, `ArduinoCloud.update()` loop, and `9600` baud serial logging.
- `thingProperties.h` — Arduino IoT Cloud properties (`Switch1`, `Switch2`, `Switch3`), `DEVICE_LOGIN_NAME`, and `WiFiConnectionHandler`.
- `arduino_secrets.h` — Wi-Fi (`SECRET_SSID`, `SECRET_OPTIONAL_PASS`) and `SECRET_DEVICE_KEY`.
- `sketch.json` — Target board metadata (`esp32:esp32:esp32`, `serial`).

## Setup

1. **Clone the repository**
   ```bash
   git clone https://github.com/PrakashKumarSahu/SmartSockets.git
   ```
2. **Install dependencies** in Arduino IDE / Arduino Cloud:
   - Board: **ESP32** (`esp32:esp32:esp32`)
   - Libraries: `ArduinoIoTCloud`, `Arduino_ConnectionHandler`
3. **Configure Arduino IoT Cloud & credentials** *(do not commit real secrets)*:
   - Create three `CloudLight` variables named `Switch1`, `Switch2`, and `Switch3` in your Arduino IoT Cloud Thing.
   - Set `DEVICE_LOGIN_NAME` in `thingProperties.h`.
   - Set `SECRET_SSID`, `SECRET_OPTIONAL_PASS`, and `SECRET_DEVICE_KEY` in `arduino_secrets.h`.
4. **Flash & link**:
   - Upload `SmartSockets.ino` and open Serial Monitor at **9600 baud** (`setDebugMessageLevel(2)`).
   - Link your Arduino IoT Cloud account in **Google Home** to control Switch 1, Switch 2, and Switch 3 by voice.

## Hardware & Working Demo

### Internal Hardware Build

![Internal Hardware Build](demo.jpeg)

*ESP32, 3 relay modules, and AC-DC supply module wired inside the extension strip.*

### Working Demo Video

- **[Watch Working Demo (YouTube Shorts)](https://www.youtube.com/shorts/-10Wqv2Qu_4)** — Controlling the smart sockets remotely via Google Assistant & Google Home.
