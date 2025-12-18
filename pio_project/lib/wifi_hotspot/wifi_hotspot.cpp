#include <WiFi.h>
#include "wifi_hotspot.h"

// Default credentials used when user doesn't pick a network or provides no password.
const String DEFAULT_SSID = "Proximus-Home-612561"; // default SSID
const String DEFAULT_PASSWORD = "[REDACTED_PASSWORD]"; // default password
uint8_t counter = 0;

// Read a line from Serial with timeout (ms). Returns empty string on timeout.
String readSerialLine(unsigned long timeoutMs = 15000, bool echo = false, char maskChar = 0) {
    String s;
    unsigned long start = millis();
    while (millis() - start < timeoutMs) {
        while (Serial.available()) {
            char c = (char)Serial.read();
            if (c == '\r') continue; // ignore
            if (c == '\n') {
                Serial.println();
                return s;
            }
            s += c;
            if (maskChar) {
                Serial.print(maskChar);
            } else if (echo) {
                Serial.print(c);
            }
        }
        delay(10);
    }
    Serial.println();
    return s;
}

bool wifi_hotspot_init() {

    String ssid     = DEFAULT_SSID;
    String password = DEFAULT_PASSWORD;

    WiFi.disconnect(true);
    delay(1000);
    WiFi.mode(WIFI_STA);

    while (true) {

        // WiFi networks
        Serial.println("Scanning for WiFi networks...");
        int n = WiFi.scanNetworks();

        // No networks found → rescan only
        if (n == 0) {
            Serial.println("No WiFi networks found. Rescanning...");
            delay(2000);
            continue;
        }

        // Show available networks
        Serial.print(n);
        Serial.println(" networks found:");

        for (int i = 0; i < n; i++) {
            Serial.print(i + 1);
            Serial.print(": ");
            Serial.print(WiFi.SSID(i));
            Serial.print(" (RSSI ");
            Serial.print(WiFi.RSSI(i));
            Serial.print(" dBm) ");
            Serial.println(
                WiFi.encryptionType(i) == WIFI_AUTH_OPEN ? "Open" : "Encrypted"
            );
        }

        Serial.println();
        Serial.print(n + 1);
        Serial.println(": Rescan");
        Serial.println();
        Serial.println("Enter option number (or 'c' to cancel and use Network AP):");

        String input = readSerialLine(30000, true, 0);
        input.trim();

        if (input.equalsIgnoreCase("c")) {
            Serial.println("User cancelled WiFi selection.");
            return false; // caller will fallback to Network AP
        }

        // Handle user selection
        if (input.length() == 0 || input.toInt() == 0) {
            Serial.println("Using default credentials.");
            ssid     = DEFAULT_SSID;
            password = DEFAULT_PASSWORD;
        } 
        else {
            int choice = input.toInt();

            if (choice == n + 1) {
                Serial.println("Rescanning...");
                continue;
            }

            if (choice < 1 || choice > n) {
                Serial.println("Invalid choice. Rescanning...");
                continue;
            }

            int idx = choice - 1;
            ssid = WiFi.SSID(idx);

            if (WiFi.encryptionType(idx) == WIFI_AUTH_OPEN) {
                password = "";
                Serial.println("Open network selected.");
            } 
            else {
                Serial.println("Encrypted network. Enter password (leave empty for default):");
                String pwd = readSerialLine(30000, false, '*');
                pwd.trim();

                if (pwd.length() == 0) {
                    Serial.println("Using default credentials.");
                    ssid     = DEFAULT_SSID;
                    password = DEFAULT_PASSWORD;
                } else {
                    password = pwd;
                }
            }
        }

        // Attempt WiFi connection
        Serial.println("Connecting to WiFi: " + ssid);
        WiFi.begin(ssid.c_str(), password.length() ? password.c_str() : nullptr);

        int retries = 0;
        while (WiFi.status() != WL_CONNECTED && retries < 30) {
            delay(2000);
            Serial.print(WiFi.status());
            retries++;

            if (WiFi.status() == WL_CONNECTION_LOST ||
                WiFi.status() == WL_CONNECT_FAILED ||
                WiFi.status() == WL_NO_SSID_AVAIL) {

                Serial.println();
                Serial.println("Connection failed. Rescanning networks...");
                ssid     = DEFAULT_SSID;
                password = DEFAULT_PASSWORD;
                break;
            }
        }

        if (WiFi.status() == WL_CONNECTED) {
            break;
        }

        // If we get here and are not connected, give user a chance to cancel
        Serial.println();
        Serial.println("Unable to connect after attempts. Type 'r' to rescan, 'c' to cancel and use Network AP, or press Enter to retry with defaults:");
        String cmd = readSerialLine(15000, true, 0);
        cmd.trim();
        if (cmd.equalsIgnoreCase("c")) {
            Serial.println("User requested cancel. Falling back to Network AP.");
            return false;
        } else if (cmd.equalsIgnoreCase("r")) {
            Serial.println("Rescanning...");
            ssid     = DEFAULT_SSID;
            password = DEFAULT_PASSWORD;
            continue;
        } else {
            Serial.println("Retrying with default credentials...");
            ssid     = DEFAULT_SSID;
            password = DEFAULT_PASSWORD;
            continue;
        }
    }

    // Connected successfully  
    Serial.println();
    Serial.println("WiFi connected.");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
    return true;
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

