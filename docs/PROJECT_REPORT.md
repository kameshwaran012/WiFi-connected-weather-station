# Project Report: ESP32 WiFi Weather Station

## Aim

To build a WiFi-connected weather station using an ESP32 that measures
temperature, humidity and atmospheric pressure, displays readings on an OLED,
publishes them to an MQTT broker and presents live graphs on a web dashboard.

## Components

- ESP32 development board
- DHT22 temperature and humidity sensor
- BMP280 pressure sensor
- SSD1306 OLED display
- 10 kΩ pull-up resistor
- Breadboard and jumper wires

## Working principle

The DHT22 provides digital temperature and humidity values through GPIO4.
The BMP280 communicates over I2C and provides pressure in pascals, which the
firmware converts to hectopascals. The SSD1306 OLED shares the I2C bus on
GPIO21 and GPIO22 and displays the latest readings and ESP32 IP address.

Every five seconds the ESP32 creates a JSON reading containing a millisecond
timestamp, temperature, humidity, pressure and estimated altitude. The
reading is printed to Serial, shown on the OLED, stored in a 60-entry history
buffer, published to the MQTT topic `weatherstation/readings`, and made
available through the dashboard API.

The ESP32 also runs a small HTTP server. Its home page contains a dashboard
that fetches `/api/history` every five seconds and draws live line graphs
using Chart.js. The dashboard can therefore be opened from a phone or laptop
on the same WiFi network without a separate computer server.

MQTT commands provide two-way communication. Publishing `read_now` to
`weatherstation/command` requests an immediate reading, while `led_on` and
`led_off` control the status LED. A retained status topic reports whether the
station is online or offline.

## Software design

Configuration values are separated into `config.h`. WiFi and MQTT credentials
are separated into `secrets.h`, which is excluded from GitHub to avoid
publishing a home WiFi password. Simulation mode can generate realistic
readings before the sensors are connected.

## Expected result

After uploading, the OLED shows live weather values and the ESP32 IP address.
Opening that address in a browser shows current values and updating graphs.
An MQTT client subscribed to `weatherstation/readings` receives a JSON message
every five seconds.

## Limitations and future improvements

- History is stored only in RAM and is lost after reset.
- The public MQTT broker is for learning; a private authenticated broker is
  better for real use.
- An RTC or NTP time can replace uptime timestamps with real date and time.
- Rain, wind speed, air-quality and UV sensors can be added.
- Data can be stored in a cloud database for long-term charts and alerts.
- A battery and solar panel can make the station portable.

## Conclusion

The project combines sensor interfacing, I2C, WiFi, MQTT publish/subscribe,
embedded web serving, JSON and live data visualisation in one IoT system.
