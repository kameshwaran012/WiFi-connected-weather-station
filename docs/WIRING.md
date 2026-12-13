# Wiring Guide

Disconnect the ESP32 from USB while wiring.

## Important voltage note

The ESP32 is a **3.3 V** device. Power the DHT22, BMP280 module and OLED from
the ESP32 **3V3** pin unless your exact module documentation says otherwise.
Do not connect 5 V signals directly to ESP32 GPIO pins.

## DHT22

| DHT22 pin | Connection |
|---|---|
| VCC | ESP32 3V3 |
| DATA | ESP32 GPIO4 |
| GND | ESP32 GND |

Connect a 10 kΩ pull-up resistor between DATA and 3V3. Some DHT22 breakout
boards already include this resistor.

## SSD1306 OLED, I2C

| OLED pin | Connection |
|---|---|
| VCC | ESP32 3V3 |
| GND | ESP32 GND |
| SDA | ESP32 GPIO21 |
| SCL | ESP32 GPIO22 |

Default I2C address in the code: `0x3C`.

## BMP280 pressure sensor, I2C

| BMP280 pin | Connection |
|---|---|
| VCC | ESP32 3V3 |
| GND | ESP32 GND |
| SDA | ESP32 GPIO21 |
| SCL | ESP32 GPIO22 |

Default I2C address in the code: `0x76`. Some modules use `0x77`; change
`BMP280_I2C_ADDRESS` in `config.h` if the Serial Monitor says the BMP280 was
not found.

The OLED and BMP280 share the same I2C bus because they have different I2C
addresses.

## Common ground

All modules must share the ESP32 GND.
