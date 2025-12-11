#include "wifi_eduroam.h"
#include "wifi_credentials.h"
#include <WiFi.h>
#include "esp_wifi.h"
#include "esp_wpa2.h"       // <- Required for WPA2 Enterprise problem not supported by pio

uint8_t counter = 0;

void wifi_init(){
    WiFi.disconnect(); // disconnect to wifi
    WiFi.mode(WIFI_STA); // init wifi mode
    
    Serial.println("Connecting to WiFi network: " + String(WIFI_SSID));
    // esp_wpa2_config_t config = WPA2_CONFIG_INIT_DEFAULT(); // problem not supported by pio

    esp_wifi_sta_wpa2_ent_set_identity((uint8_t *)WIFI_USERNAME, strlen(WIFI_USERNAME));
    esp_wifi_sta_wpa2_ent_set_username((uint8_t *)WIFI_USERNAME, strlen(WIFI_USERNAME));
    esp_wifi_sta_wpa2_ent_set_ca_cert((uint8_t *)WIFI_CA_CERT, strlen(WIFI_CA_CERT));
    esp_wifi_sta_wpa2_ent_set_password((uint8_t *)WIFI_PASSWORD, strlen(WIFI_PASSWORD));
    delay(2000);

    // esp_wifi_sta_wpa2_ent_enable(&config);


    Serial.println(WIFI_CA_CERT);
    WiFi.begin(WIFI_SSID);
    while(WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
        counter++;
        if (counter > 30)   {
            // After 5 minutes, restart the ESP
            Serial.println("Failed to connect to WiFi. Restarting...");
            ESP.restart();
        }

    }
}
