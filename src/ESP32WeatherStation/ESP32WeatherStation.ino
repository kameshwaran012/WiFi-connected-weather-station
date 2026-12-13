/*
  Week 3 Mini Project - WiFi-Connected ESP32 Weather Station
  -----------------------------------------------------------
  Reads temperature + humidity (DHT22) and pressure (BMP280),
  displays readings on a 0.96" SSD1306 OLED, publishes JSON via MQTT,
  and serves a live web dashboard with graphs from the ESP32 itself.

  Libraries to install from Arduino Library Manager:
    - DHT sensor library by Adafruit
    - Adafruit BMP280 Library
    - Adafruit SSD1306
    - Adafruit GFX Library
    - PubSubClient by Nick O'Leary

  Before uploading:
    1. Copy secrets.example.h to secrets.h
    2. Put your WiFi name/password in secrets.h
    3. Select an ESP32 board, e.g. "ESP32 Dev Module"
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_BMP280.h>
#include <DHT.h>

#include "config.h"
#include "secrets.h"

#if ENABLE_WIFI
#include <WiFi.h>
#include <WebServer.h>
#include <PubSubClient.h>
#endif

#define DHT_TYPE DHT22

DHT dht(DHT_PIN, DHT_TYPE);
Adafruit_BMP280 bmp;
Adafruit_SSD1306 display(128, 64, &Wire, -1);

#if ENABLE_WIFI
WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);
WebServer server(80);
#endif

struct WeatherReading {
  unsigned long timestampMs;
  float temperatureC;
  float humidityPercent;
  float pressureHpa;
  float altitudeM;
};

WeatherReading history[HISTORY_SIZE];
size_t historyCount = 0;
size_t historyNext = 0;
WeatherReading latest = {0, NAN, NAN, NAN, NAN};
bool oledReady = false;
bool bmpReady = false;
unsigned long lastSampleAt = 0;
unsigned long lastMqttAttemptAt = 0;

String jsonNumber(float value, uint8_t decimals) {
  if (isnan(value) || isinf(value)) return "null";
  return String(value, decimals);
}

String readingToJson(const WeatherReading &r) {
  String json = "{";
  json += "\"timestamp_ms\":" + String(r.timestampMs);
  json += ",\"temperature_c\":" + jsonNumber(r.temperatureC, 2);
  json += ",\"humidity_percent\":" + jsonNumber(r.humidityPercent, 1);
  json += ",\"pressure_hpa\":" + jsonNumber(r.pressureHpa, 2);
  json += ",\"altitude_m\":" + jsonNumber(r.altitudeM, 1);
  json += "}";
  return json;
}

WeatherReading readSensors() {
  WeatherReading r;
  r.timestampMs = millis();

#if SIMULATION_MODE
  const float t = millis() / 1000.0f;
  r.temperatureC = 29.0f + 3.0f * sin(t / 30.0f);
  r.humidityPercent = 62.0f + 12.0f * sin(t / 45.0f);
  r.pressureHpa = 1012.0f + 4.0f * sin(t / 90.0f);
  r.altitudeM = 120.0f + 5.0f * sin(t / 90.0f);
#else
  r.temperatureC = dht.readTemperature();
  r.humidityPercent = dht.readHumidity();
  if (bmpReady) {
    r.pressureHpa = bmp.readPressure() / 100.0f;  // Pa -> hPa
    r.altitudeM = bmp.readAltitude(1013.25f);
  } else {
    r.pressureHpa = NAN;
    r.altitudeM = NAN;
  }
#endif
  return r;
}

void addToHistory(const WeatherReading &r) {
  history[historyNext] = r;
  historyNext = (historyNext + 1) % HISTORY_SIZE;
  if (historyCount < HISTORY_SIZE) historyCount++;
  latest = r;
}

String historyToJson() {
  String json = "[";
  const size_t start = (historyNext + HISTORY_SIZE - historyCount) % HISTORY_SIZE;
  for (size_t i = 0; i < historyCount; i++) {
    if (i) json += ",";
    json += readingToJson(history[(start + i) % HISTORY_SIZE]);
  }
  json += "]";
  return json;
}

void showOnOled(const WeatherReading &r) {
  if (!oledReady) return;
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("WEATHER STATION");
  display.println("----------------");
  display.print("Temp: ");
  if (isnan(r.temperatureC)) display.println("NA");
  else { display.print(r.temperatureC, 1); display.println(" C"); }
  display.print("Humidity: ");
  if (isnan(r.humidityPercent)) display.println("NA");
  else { display.print(r.humidityPercent, 0); display.println(" %"); }
  display.print("Pressure: ");
  if (isnan(r.pressureHpa)) display.println("NA");
  else { display.print(r.pressureHpa, 1); display.println(" hPa"); }
#if ENABLE_WIFI
  display.print("IP: ");
  display.println(WiFi.status() == WL_CONNECTED ? WiFi.localIP().toString() : "offline");
#endif
  display.display();
}

#if ENABLE_WIFI
void mqttCallback(char *topic, byte *payload, unsigned int length) {
  String message;
  for (unsigned int i = 0; i < length; i++) message += static_cast<char>(payload[i]);
  Serial.print("MQTT command on ");
  Serial.print(topic);
  Serial.print(": ");
  Serial.println(message);

  if (message == "read_now") {
    const WeatherReading r = readSensors();
    addToHistory(r);
    showOnOled(r);
    mqtt.publish(MQTT_TOPIC_READINGS, readingToJson(r).c_str(), true);
  } else if (message == "led_on") {
    digitalWrite(STATUS_LED_PIN, HIGH);
  } else if (message == "led_off") {
    digitalWrite(STATUS_LED_PIN, LOW);
  }
}

void connectWiFi() {
  Serial.print("Connecting to WiFi");
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  const unsigned long startedAt = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - startedAt < 20000) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("WiFi connected. Dashboard: http://");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("WiFi connection timed out. Check secrets.h.");
  }
}

void ensureMqttConnected() {
  if (WiFi.status() != WL_CONNECTED || mqtt.connected()) return;
  if (millis() - lastMqttAttemptAt < MQTT_RECONNECT_INTERVAL_MS) return;
  lastMqttAttemptAt = millis();

  Serial.print("Connecting to MQTT broker...");
  const bool connected = strlen(MQTT_USERNAME) > 0
      ? mqtt.connect(MQTT_CLIENT_ID, MQTT_USERNAME, MQTT_PASSWORD,
                     MQTT_TOPIC_STATUS, 0, true, "offline")
      : mqtt.connect(MQTT_CLIENT_ID, MQTT_TOPIC_STATUS, 0, true, "offline");

  if (connected) {
    Serial.println(" connected");
    mqtt.publish(MQTT_TOPIC_STATUS, "online", true);
    mqtt.subscribe(MQTT_TOPIC_COMMAND);
  } else {
    Serial.print(" failed, state=");
    Serial.println(mqtt.state());
  }
}

const char DASHBOARD_HTML[] PROGMEM = R"HTML(
<!doctype html>
<html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>ESP32 Weather Station</title>
<script src="https://cdn.jsdelivr.net/npm/chart.js"></script>
<style>
body{font-family:Arial,sans-serif;background:#0f172a;color:#e2e8f0;margin:0;padding:20px}
h1{text-align:center}.cards{display:grid;grid-template-columns:repeat(auto-fit,minmax(180px,1fr));gap:14px}
.card,.panel{background:#1e293b;border-radius:14px;padding:16px}.value{font-size:32px;font-weight:bold}
.panel{margin-top:16px}canvas{max-height:300px}
</style></head><body>
<h1>🌦️ ESP32 Weather Station</h1>
<div class="cards">
<div class="card">Temperature<div class="value" id="temp">-- °C</div></div>
<div class="card">Humidity<div class="value" id="hum">-- %</div></div>
<div class="card">Pressure<div class="value" id="press">-- hPa</div></div>
</div>
<div class="panel"><canvas id="chart"></canvas></div>
<script>
const chart=new Chart(document.getElementById('chart'),{type:'line',
data:{labels:[],datasets:[
{label:'Temperature °C',data:[],borderColor:'#f97316',tension:.3},
{label:'Humidity %',data:[],borderColor:'#38bdf8',tension:.3},
{label:'Pressure hPa',data:[],borderColor:'#4ade80',tension:.3,yAxisID:'y1'}]},
options:{responsive:true,scales:{y1:{position:'right',grid:{drawOnChartArea:false}}}}});
async function refresh(){
 const rows=await (await fetch('/api/history')).json();
 if(!rows.length)return;
 const last=rows[rows.length-1];
 temp.textContent=(last.temperature_c??'--')+' °C';
 hum.textContent=(last.humidity_percent??'--')+' %';
 press.textContent=(last.pressure_hpa??'--')+' hPa';
 chart.data.labels=rows.map(r=>Math.round(r.timestamp_ms/1000)+'s');
 chart.data.datasets[0].data=rows.map(r=>r.temperature_c);
 chart.data.datasets[1].data=rows.map(r=>r.humidity_percent);
 chart.data.datasets[2].data=rows.map(r=>r.pressure_hpa);
 chart.update();
}
refresh();setInterval(refresh,5000);
</script></body></html>
)HTML";

void startWebServer() {
  server.on("/", []() { server.send_P(200, "text/html", DASHBOARD_HTML); });
  server.on("/api/latest", []() {
    server.send(200, "application/json", readingToJson(latest));
  });
  server.on("/api/history", []() {
    server.send(200, "application/json", historyToJson());
  });
  server.begin();
  Serial.println("Web dashboard server started");
}
#endif

void setup() {
  Serial.begin(115200);
  pinMode(STATUS_LED_PIN, OUTPUT);
  digitalWrite(STATUS_LED_PIN, LOW);
  Wire.begin(21, 22);
  dht.begin();

  oledReady = display.begin(SSD1306_SWITCHCAPVCC, OLED_I2C_ADDRESS);
  if (!oledReady) Serial.println("OLED not found at 0x3C");
  bmpReady = bmp.begin(BMP280_I2C_ADDRESS);
  if (!bmpReady) Serial.println("BMP280 not found; check address 0x76/0x77");

#if ENABLE_WIFI
  connectWiFi();
  mqtt.setServer(MQTT_BROKER, MQTT_PORT);
  mqtt.setCallback(mqttCallback);
  mqtt.setBufferSize(512);
  startWebServer();
#endif

  Serial.println("ESP32 Weather Station ready");
}

void loop() {
#if ENABLE_WIFI
  if (WiFi.status() != WL_CONNECTED) connectWiFi();
  ensureMqttConnected();
  mqtt.loop();
  server.handleClient();
#endif

  if (millis() - lastSampleAt >= SAMPLE_INTERVAL_MS || lastSampleAt == 0) {
    lastSampleAt = millis();
    const WeatherReading r = readSensors();
    addToHistory(r);
    showOnOled(r);
    const String json = readingToJson(r);
    Serial.println(json);

#if ENABLE_WIFI
    if (mqtt.connected()) {
      mqtt.publish(MQTT_TOPIC_READINGS, json.c_str(), true);
    }
#endif
    digitalWrite(STATUS_LED_PIN, HIGH);
    delay(80);
    digitalWrite(STATUS_LED_PIN, LOW);
  }
}
