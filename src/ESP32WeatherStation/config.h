#pragma once

// 1 = generate demo readings if sensors are not connected yet.
// 0 = read the real DHT22 and BMP280 sensors.
#define SIMULATION_MODE 0

// 1 = connect to WiFi, MQTT and serve the dashboard.
// 0 = OLED/Serial only, useful for first hardware test.
#define ENABLE_WIFI 1

constexpr uint8_t DHT_PIN = 4;
constexpr uint8_t STATUS_LED_PIN = 2;

// ESP32 default I2C pins: SDA = GPIO21, SCL = GPIO22.
// SSD1306 OLED address is usually 0x3C. BMP280 is usually 0x76 or 0x77.
constexpr uint8_t OLED_I2C_ADDRESS = 0x3C;
constexpr uint8_t BMP280_I2C_ADDRESS = 0x76;

constexpr unsigned long SAMPLE_INTERVAL_MS = 5000;
constexpr unsigned long MQTT_RECONNECT_INTERVAL_MS = 5000;
constexpr size_t HISTORY_SIZE = 60;  // 60 readings = 5 minutes at 5 s intervals

constexpr const char *MQTT_TOPIC_READINGS = "weatherstation/readings";
constexpr const char *MQTT_TOPIC_STATUS = "weatherstation/status";
constexpr const char *MQTT_TOPIC_COMMAND = "weatherstation/command";
