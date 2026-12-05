/*
  IoT Temperature & Humidity Monitor
  Board: ESP32 DevKit v1
  Sensor: DHT22
  Simulator: Wokwi (no physical hardware required)

  Publishes readings as JSON to a public MQTT test broker and prints
  them to the Serial Monitor. Do not publish private/personal data.
*/

#include <WiFi.h>
#include <PubSubClient.h>
#include "DHT.h"

#define DHT_PIN 15
#define DHT_TYPE DHT22

const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";

// Public test broker. It is not private or suitable for sensitive data.
const char* MQTT_SERVER = "broker.hivemq.com";
const int MQTT_PORT = 1883;

// Change this topic to something unique before using the project.
const char* MQTT_TOPIC = "demo/iot-temp-humidity/change-this-topic";

const unsigned long PUBLISH_INTERVAL_MS = 10000;

DHT dht(DHT_PIN, DHT_TYPE);
WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);

unsigned long lastPublish = 0;

void connectWiFi() {
  Serial.print("Connecting to Wi-Fi");
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 30) {
    delay(500);
    Serial.print(".");
    attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println();
    Serial.print("Wi-Fi connected. IP: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println();
    Serial.println("Wi-Fi connection not available. Local readings will continue.");
  }
}

void connectMQTT() {
  if (WiFi.status() != WL_CONNECTED) return;

  mqtt.setServer(MQTT_SERVER, MQTT_PORT);

  while (!mqtt.connected()) {
    Serial.print("Connecting to MQTT broker...");
    String clientId = "esp32-temp-humidity-";
    clientId += String((uint32_t)ESP.getEfuseMac(), HEX);

    if (mqtt.connect(clientId.c_str())) {
      Serial.println("connected");
    } else {
      Serial.print("failed, state=");
      Serial.print(mqtt.state());
      Serial.println(". Retrying in 3 seconds.");
      delay(3000);
      // Avoid getting stuck forever if the public broker is unavailable.
      if (WiFi.status() != WL_CONNECTED) break;
      static int retries = 0;
      retries++;
      if (retries >= 3) break;
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(500);

  Serial.println();
  Serial.println("==================================");
  Serial.println(" IoT Temperature & Humidity Monitor");
  Serial.println("==================================");

  dht.begin();
  connectWiFi();
  connectMQTT();
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
  }

  if (WiFi.status() == WL_CONNECTED && !mqtt.connected()) {
    connectMQTT();
  }
  mqtt.loop();

  unsigned long now = millis();
  if (now - lastPublish >= PUBLISH_INTERVAL_MS) {
    lastPublish = now;

    float humidity = dht.readHumidity();
    float temperature = dht.readTemperature(); // Celsius

    if (isnan(humidity) || isnan(temperature)) {
      Serial.println("Sensor read failed. Check DHT22 wiring in diagram.json.");
      return;
    }

    Serial.println();
    Serial.println("----- SENSOR READING -----");
    Serial.print("Temperature: ");
    Serial.print(temperature, 1);
    Serial.println(" °C");
    Serial.print("Humidity: ");
    Serial.print(humidity, 1);
    Serial.println(" %");

    char payload[120];
    snprintf(payload, sizeof(payload),
             "{\"temperature_c\":%.1f,\"humidity_percent\":%.1f}",
             temperature, humidity);

    if (mqtt.connected()) {
      bool sent = mqtt.publish(MQTT_TOPIC, payload);
      Serial.print("MQTT publish: ");
      Serial.println(sent ? "success" : "failed");
      Serial.print("Topic: ");
      Serial.println(MQTT_TOPIC);
      Serial.print("JSON: ");
      Serial.println(payload);
    } else {
      Serial.println("MQTT is offline; reading shown locally only.");
    }
  }

  delay(10);
}
