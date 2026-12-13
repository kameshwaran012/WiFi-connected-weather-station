# Week 3 ESP32 WiFi Weather Station

A WiFi-connected weather station built with an ESP32. It reads temperature,
humidity and atmospheric pressure, displays the values on an OLED, publishes
JSON readings to an MQTT broker, and serves a web dashboard with live graphs.

## Project requirement

> Build a WiFi-connected weather station: ESP32 reads temperature, humidity,
> and pressure sensors, displays data on OLED, publishes readings via MQTT to
> a broker, and a web dashboard shows live graphs.

## Features

- ESP32 WiFi connection with automatic reconnect
- DHT22 temperature and humidity sensing
- BMP280 pressure and estimated altitude sensing over I2C
- 0.96-inch SSD1306 OLED display over I2C
- MQTT publish to `weatherstation/readings`
- MQTT subscribe to `weatherstation/command`
  (`read_now`, `led_on`, `led_off`)
- Retained online/offline status on `weatherstation/status`
- Built-in web dashboard at the ESP32 IP address
- Live Chart.js graphs for temperature, humidity and pressure
- JSON APIs: `/api/latest` and `/api/history`
- Last 60 readings kept in memory
- Simulation mode for testing without sensors
- Standalone dashboard demo in `dashboard/index.html`
- WiFi password kept in `secrets.h`, excluded from GitHub by `.gitignore`

## Hardware required

| Component | Quantity |
|---|---:|
| ESP32 development board | 1 |
| DHT22 temperature/humidity sensor | 1 |
| BMP280 pressure sensor module | 1 |
| 0.96" SSD1306 OLED, I2C | 1 |
| 10 kΩ resistor for DHT22 data pull-up | 1 |
| Breadboard and jumper wires | 1 set |
| USB cable | 1 |

## Pin connections

| Device | ESP32 pin |
|---|---|
| DHT22 data | GPIO4 |
| OLED SDA | GPIO21 |
| OLED SCL | GPIO22 |
| BMP280 SDA | GPIO21 |
| BMP280 SCL | GPIO22 |
| Status LED | GPIO2, built-in on many boards |

See [`docs/WIRING.md`](docs/WIRING.md) for complete wiring and voltage notes.

## Software setup

1. Install Arduino IDE.
2. Install the ESP32 board package from Espressif using Boards Manager.
3. Install these libraries from Library Manager:
   - DHT sensor library by Adafruit
   - Adafruit BMP280 Library
   - Adafruit SSD1306
   - Adafruit GFX Library
   - PubSubClient by Nick O'Leary
4. Copy `src/ESP32WeatherStation/secrets.example.h` to
   `src/ESP32WeatherStation/secrets.h`.
5. Edit `secrets.h` and enter your WiFi name and password.
6. Open `src/ESP32WeatherStation/ESP32WeatherStation.ino`.
7. Select **ESP32 Dev Module** and the correct COM port.
8. Upload the sketch.
9. Open Serial Monitor at **115200 baud**.
10. Note the dashboard address printed in Serial Monitor, for example
    `http://192.168.1.50`, and open it in a browser on the same WiFi network.

## MQTT

Default learning broker: `broker.hivemq.com:1883`

| Topic | Direction | Purpose |
|---|---|---|
| `weatherstation/readings` | ESP32 publishes | JSON weather readings |
| `weatherstation/status` | ESP32 publishes | Retained `online`/`offline` status |
| `weatherstation/command` | ESP32 subscribes | `read_now`, `led_on`, `led_off` |

Example payload:

```json
{
  "timestamp_ms": 60000,
  "temperature_c": 29.40,
  "humidity_percent": 64.2,
  "pressure_hpa": 1011.85,
  "altitude_m": 124.6
}
```

The public HiveMQ broker is suitable for learning only. Anyone can see or
publish to public topics, so use a private broker with authentication for a
real deployment. Change `MQTT_CLIENT_ID` in `secrets.h` to a unique value.

## Dashboard demo without hardware

Open `dashboard/index.html` in a browser. It starts in demo mode with
simulated live graphs. Enter the ESP32 IP address and click **Connect** to
load real readings from `/api/history`.

Python simulation:

```bash
python3 simulation/simulate_weather.py --samples 12
python3 -m unittest discover -s tests -v
```

## Project structure

```text
week3-esp32-weather-station/
├── README.md
├── assets/circuit-diagram.svg
├── dashboard/index.html
├── docs/
│   ├── PROJECT_REPORT.md
│   ├── TESTING.md
│   └── WIRING.md
├── simulation/simulate_weather.py
├── src/ESP32WeatherStation/
│   ├── ESP32WeatherStation.ino
│   ├── config.h
│   └── secrets.example.h
└── tests/test_simulation.py
```

## Concepts used

- I2C communication with OLED and BMP280
- Digital sensor interfacing with DHT22
- ESP32 WiFi station mode
- MQTT publish/subscribe messaging
- Embedded HTTP web server
- JSON data formatting
- Live data visualisation with Chart.js
- Ring-buffer history storage

## Author

Kameshwaran M, BE Electronics and Communication Engineering
