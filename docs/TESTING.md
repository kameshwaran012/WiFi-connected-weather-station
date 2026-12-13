# Testing Checklist

## Wiring

- [ ] ESP32 disconnected while wiring.
- [ ] DHT22 data connects to GPIO4 with a 10 kΩ pull-up to 3V3.
- [ ] OLED and BMP280 SDA connect to GPIO21.
- [ ] OLED and BMP280 SCL connect to GPIO22.
- [ ] Modules are powered from 3V3, not 5 V.
- [ ] All grounds are common.

## Upload and Serial Monitor

- [ ] `secrets.h` created from `secrets.example.h`.
- [ ] Correct WiFi name and password entered.
- [ ] ESP32 Dev Module and correct COM port selected.
- [ ] Sketch uploads without errors.
- [ ] Serial Monitor set to 115200 baud.
- [ ] JSON readings print every five seconds.
- [ ] Dashboard IP address is printed.

## OLED and sensors

- [ ] OLED shows temperature, humidity, pressure and IP address.
- [ ] Breathing gently near DHT22 increases humidity.
- [ ] Warming DHT22 slowly increases temperature.
- [ ] Pressure reading is near local atmospheric pressure.
- [ ] If BMP280 is not found, try I2C address `0x77` in `config.h`.

## WiFi, MQTT and dashboard

- [ ] Phone/laptop is on the same WiFi network as ESP32.
- [ ] Dashboard opens at `http://<ESP32-IP>`.
- [ ] Cards and graphs update every five seconds.
- [ ] `/api/latest` returns JSON.
- [ ] `/api/history` returns a JSON array.
- [ ] MQTT client subscribed to `weatherstation/readings` receives JSON.
- [ ] Publishing `read_now` to `weatherstation/command` creates a reading.
- [ ] Publishing `led_on` and `led_off` controls the status LED.

## Simulation

Set `SIMULATION_MODE` to `1` in `config.h` to test OLED, MQTT and dashboard
without sensors. Return it to `0` for the final hardware demonstration.

```bash
python3 simulation/simulate_weather.py --samples 12
python3 -m unittest discover -s tests -v
```
