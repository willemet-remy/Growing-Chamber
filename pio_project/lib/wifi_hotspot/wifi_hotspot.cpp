#include <WiFi.h>
#include "wifi_hotspot.h"

// Default credentials used when user doesn't pick a network or provides no password.
String ssid = "Proximus-Home-612561"; // default SSID
String password = "[REDACTED_PASSWORD]"; // default password
uint8_t counter = 0;

// Read a line from Serial with timeout (ms). Returns empty string on timeout.
String readSerialLine(unsigned long timeoutMs = 30000) {
    String s;
    unsigned long start = millis();
    while (millis() - start < timeoutMs) {
        while (Serial.available()) {
            char c = (char)Serial.read();
            if (c == '\r') continue; // ignore
            if (c == '\n') return s;
            s += c;
        }
        delay(10);
    }
    return s;
}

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

        // Offer interactive selection via Serial
        Serial.println();
        Serial.println("Enter network number to use it, or 0 to use default credentials (timeout 30s):");
        String input = readSerialLine(30000);
        input.trim();
        if (input.length() == 0) {
            Serial.println("No selection made. Using default credentials.");
        } else {
            int choice = input.toInt();
            if (choice <= 0 || choice > n) {
                Serial.println("Invalid choice. Using default credentials.");
            } else {
                int idx = choice - 1;
                String chosenSSID = WiFi.SSID(idx);
                bool isOpen = (WiFi.encryptionType(idx) == WIFI_AUTH_OPEN);
                Serial.print("You chose: "); Serial.println(chosenSSID);
                if (!isOpen) {
                    Serial.println("Network appears encrypted. Enter password (or leave empty to use default):");
                    String pwd = readSerialLine(30000);
                    pwd.trim();
                    if (pwd.length() == 0) {
                        Serial.println("No password entered. Falling back to default credentials.");
                    } else {
                        ssid = chosenSSID;
                        password = pwd;
                    }
                } else {
                    // Open network — no password
                    ssid = chosenSSID;
                    password = "";
                }
            }
        }
    }

    //Wifi connection
    Serial.println("Connecting to WiFi network: " + ssid);
    if (password.length()) {
        WiFi.begin(ssid.c_str(), password.c_str());
    } else {
        WiFi.begin(ssid.c_str());
    }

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

    Serial.println();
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

