#pragma once

// Copy this file to secrets.h and fill in your own values.
// secrets.h is listed in .gitignore so your WiFi password is not uploaded.

constexpr const char *WIFI_SSID = "YOUR_WIFI_NAME";
constexpr const char *WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// Public test broker for learning. Use your own broker for a real deployment.
constexpr const char *MQTT_BROKER = "broker.hivemq.com";
constexpr uint16_t MQTT_PORT = 1883;
constexpr const char *MQTT_CLIENT_ID = "esp32-weather-station-cool";
constexpr const char *MQTT_USERNAME = "";
constexpr const char *MQTT_PASSWORD = "";
