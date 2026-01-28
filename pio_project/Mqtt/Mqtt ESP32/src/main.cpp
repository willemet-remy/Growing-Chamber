#include <WiFi.h>
#include <PubSubClient.h>

// WiFi credentials
const char* ssid = "Proximus-Home-612561";
const char* password = "[REDACTED_PASSWORD]";

// MQTT broker settings
const char* mqtt_server = "192.168.129.36";
const char* mqtt_username = "remypi";
const char* mqtt_password = "[REDACTED_PASSWORD]";

WiFiClient espClient;
PubSubClient mqttClient(espClient);

// Timer for publishing every minute
unsigned long lastMsg = 0;
const long interval = 60000; // 60 seconds

void setup_wifi() {
  delay(10);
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
    if (mqttClient.connect(clientId.c_str())) {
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
  Serial.begin(115200);
  setup_wifi();
  mqttClient.setServer(mqtt_server, 1883);
}

void loop() {
  if (!mqttClient.connected()) {
    reconnect();
  }
  mqttClient.loop();

  unsigned long now = millis();
  if (now - lastMsg > interval) {
    lastMsg = now;

    // Read analog value from A0 (GPIO36)
    int a0Value = analogRead(A0);

    // Convert to string for MQTT
    char msg[10];
    snprintf(msg, 10, "%d", a0Value);

    // Publish to MQTT
    Serial.print("Publishing A0 value: ");
    Serial.println(msg);
    mqttClient.publish("mqtt_topic", msg);
  }
}
