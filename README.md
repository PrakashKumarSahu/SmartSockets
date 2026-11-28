# SmartSockets

ESP32 smart power strip controller using **Arduino IoT Cloud** and **Google Assistant / Google Home** to switch workbench equipment remotely over Wi-Fi.

Built for an **electronics / LED TV repair workbench** to toggle tools like a **backlight tester**, **TV motherboard**, and **digital microscope** hands-free via voice or the cloud dashboard.

## Architecture

```mermaid
flowchart LR
    Voice["Google Assistant / Google Home"] --> Cloud["Arduino IoT Cloud<br/>(ESP32Light, Light, Fan)"]
    Cloud -->|Wi-Fi| ESP32["ESP32<br/>(esp32:esp32:esp32)"]
    ESP32 --> R1["GPIO 2 · Relay 1"]
    ESP32 --> R2["GPIO 4 · Relay 2"]
    ESP32 --> R3["GPIO 5 · Relay 3"]
```

## Hardware & Pin Mapping

Inside the multi-socket extension strip (`demo.jpeg`), an AC-DC power supply PCB powers an **ESP32** driving **3 single-channel relay modules** wired to the strip's outlets.

| Cloud Variable (`CloudLight`) | Mode | Pin Macro | GPIO | Callback |
| :--- | :--- | :--- | :--- | :--- |
| `ESP32Light` | `READWRITE`, `ON_CHANGE` | `ESP32_LIGHT_PIN` | `2` | `onEsp32LightChange()` |
| `Light` | `READWRITE`, `ON_CHANGE` | `LIGHT_PIN` | `4` | `onLightChange()` |
| `Fan` | `READWRITE`, `ON_CHANGE` | `FAN_PIN` | `5` | `onFanChange()` |

All pins initialize as `OUTPUT` and `LOW` on boot. In Google Home, these 3 cloud channels are named/mapped to the connected workbench devices (e.g., **Backlight**, **Motherboard**, **Microscope**).

> **Safety:** This build switches AC mains inside an extension strip. Disconnect mains power before opening the enclosure and insulate all AC/DC connections properly.

## Files

- `SmartSockets.ino` — Pin initialization, `ArduinoCloud.update()` loop, relay callbacks, and `9600` baud serial logs.
- `thingProperties.h` — Arduino IoT Cloud properties, `DEVICE_LOGIN_NAME`, and `WiFiConnectionHandler`.
- `arduino_secrets.h` — Wi-Fi (`SECRET_SSID`, `SECRET_OPTIONAL_PASS`) and `SECRET_DEVICE_KEY`.
- `sketch.json` — Board target metadata (`esp32:esp32:esp32`, `serial`).

## Setup

1. **Clone & open**
   ```bash
   git clone https://github.com/PrakashKumarSahu/SmartSockets.git
   ```
2. **Install dependencies** in Arduino IDE / Arduino Cloud:
   - Board: **ESP32** (`esp32:esp32:esp32`)
   - Libraries: `ArduinoIoTCloud`, `Arduino_ConnectionHandler`
3. **Configure credentials** *(do not commit real secrets)*:
   - Set `DEVICE_LOGIN_NAME` in `thingProperties.h`.
   - Set `SECRET_SSID`, `SECRET_OPTIONAL_PASS`, and `SECRET_DEVICE_KEY` in `arduino_secrets.h`.
4. **Flash & link**:
   - Upload `SmartSockets.ino` and check Serial Monitor at **9600 baud** (`setDebugMessageLevel(2)`).
   - Link your Arduino IoT Cloud account in the **Google Home** app for voice control.

## Hardware & Working Demo

### Internal Hardware Build

![Internal Hardware Build](demo.jpeg)

*ESP32, 3 relay modules, and AC-DC supply module wired inside the extension strip.*

### Working Demo Video

- **[Watch Working Demo (YouTube Shorts)](https://www.youtube.com/shorts/-10Wqv2Qu_4)** — Google Assistant & Google Home turning the **Backlight** on, then turning it off while activating the **Microscope** and **Motherboard**.
