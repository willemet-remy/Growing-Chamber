#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>  // Include the ArduinoJson library

// WiFi credentials (placeholders)
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// MQTT broker settings (placeholders)
const char* mqtt_server = "192.168.1.100";
const char* mqtt_topic = "growing_chamber/sensors";
const char* mqtt_username = "mqtt_user";
const char* mqtt_password = "mqtt_password";

WiFiClient espClient;
PubSubClient mqttClient(espClient);

void setup_wifi() {
  delay(10);
  Serial.begin(115200);
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
}

void reconnect() {
  while (!mqttClient.connected()) {
    Serial.print("Attempting MQTT connection...");
    String clientId = "ESP32Client-" + String(random(0xffff), HEX);
    if (mqttClient.connect(clientId.c_str(), mqtt_username, mqtt_password)) {
      Serial.println("connected");
    } else {
      Serial.print("failed, rc=");
      Serial.print(mqttClient.state());
      Serial.println(" try again in 5 seconds");
      delay(5000);
    }
  }
}

void setup() {
  setup_wifi();
  mqttClient.setServer(mqtt_server, 1883);
}


void loop() {
  if (!mqttClient.connected()) {
    reconnect();
  }
  mqttClient.loop();

  static unsigned long lastMsg = 0;
  if (millis() - lastMsg > 20000) { // Publish every 2 seconds
    lastMsg = millis();

    // Read the analog value from A0 (GPIO36)
    int a0Value = analogRead(A0);
    float voltage = a0Value * (3.3 / 4095.0); // Convert to voltage (optional)

    // Create a JSON document
    StaticJsonDocument<256> jsonDoc;
    jsonDoc["sensor"] = "Temp";
    jsonDoc["value"] = a0Value;
    jsonDoc["timestamp"] = millis(); // Optional: Include timestamp


    // Serialize the JSON document to a string
    char jsonBuffer[128];
    serializeJson(jsonDoc, jsonBuffer);

    // Publish the JSON string to the MQTT topic
    mqttClient.publish(mqtt_topic, jsonBuffer);

    // Print to serial for debugging
    Serial.print("Published JSON: ");
    Serial.println(jsonBuffer);
  }
}