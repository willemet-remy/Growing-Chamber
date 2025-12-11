#include <WiFi.h>
#include "wifi_hotspot.h"
const char* ssid = "Proximus-Home-612561"; // escape apostrophe
const char* password = "[REDACTED_PASSWORD]"; // replace with actual
uint8_t counter = 0;

void wifi_hotspot_init() {
    WiFi.disconnect(); // disconnect to wifi
    delay(1000); // give time for disconnect to take effect
    WiFi.mode(WIFI_STA);

    // Scanning wifi
    Serial.println("Scanning for WiFi networks...");
    int n = WiFi.scanNetworks();
    Serial.println("Scan done.");
    if (n == 0) {
        Serial.println("No networks found.");
    } else {
        Serial.print(n);
        Serial.println(" networks found:");
        for (int i = 0; i < n; ++i) {
            Serial.print(i + 1);
            Serial.print(": ");
            Serial.print(WiFi.SSID(i));
            Serial.print(" (RSSI: ");
            Serial.print(WiFi.RSSI(i));
            Serial.print("dBm) ");
            Serial.print((WiFi.encryptionType(i) == WIFI_AUTH_OPEN) ? "Open" : "Encrypted");
            Serial.println();
        }
    }

    //Wifi connection
    Serial.println("Connecting to WiFi network: " + String(ssid));
    WiFi.begin(ssid, password);

   int retries = 0;
    while (WiFi.status() != WL_CONNECTED && retries < 60) {
        delay(2000);
        Serial.print(WiFi.status());
        retries++;
    }

    if(WiFi.status() != WL_CONNECTED){
        Serial.println("Failed to connect to WiFi. Restarting...");
        ESP.restart();
    }      
    Serial.println("WiFi connected.");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
}

void wifi_hotspot_status() {
    wl_status_t s = WiFi.status();

    switch (s) {
        case WL_CONNECTED:
        Serial.println("Wifi Status: Connected.");
        Serial.print("IP address: ");
         Serial.println(WiFi.localIP());
            break;
        case WL_DISCONNECTED:
            Serial.println("Wifi Status: Disconnected.");
            break;
        case WL_CONNECTION_LOST:
            Serial.println("Wifi Status: Connection lost.");
            break;
        default:
            Serial.print("[WiFi] Status code: ");
            Serial.println((int)s);
    }

}

