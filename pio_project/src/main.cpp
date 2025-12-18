#include <Arduino.h>
#include "config.h"
#include "mcp_controller.h"
#include "wifi_hotspot.h"
#include "blynk_controller.h"
#include "network.h"

// true => Network AP mode; false => WiFi+Blynk mode
static bool useNetworkMode = true;

void setup() {
    Serial.begin(115200);
    delay(5000); // wait for Serial monitor

    // Mode selection: Network AP or WiFi (Blynk)
    // User can type 'N' for Network (AP + web UI) or 'W' for WiFi+Blynk. Default is WiFi.
    Serial.println("Choose mode: Wifi+Blynk or Network AP web UI. Type W or N within 10s (default: N):");

    // Helper to read a single line from Serial with timeout
    auto readSerialLineMain = [](unsigned long timeoutMs = 10000, bool echo = true) {
        String s;
        unsigned long start = millis();
        while (millis() - start < timeoutMs) {
            while (Serial.available()) {
                char c = (char)Serial.read();
                if (c == '\r') continue;
                if (c == '\n') {
                    if (echo) Serial.println();
                    return s;
                }
                s += c;
                if (echo) Serial.print(c);
            }
            delay(10);
        }
        if (echo) Serial.println();
        return s;
    };

    String mode = readSerialLineMain(10000, true);
    mode.trim();
    char m = 0;
    if (mode.length() > 0) {
        m = mode.charAt(0);
        if (m >= 'A' && m <= 'Z') m += 32; // to lower
    }

    // Default: Network AP mode. If user types 'w' -> WiFi+Blynk mode.
    useNetworkMode = (m != 'w');

   useNetworkMode = (m != 'w');

    // Initialize MCP 
    Serial.println("Initializing MCP...");
    mcpInit();
    Serial.println("MCP initialized");

    // Select operating mode
    if (useNetworkMode) {

        Serial.println("Starting Network (AP) mode...");
        network_init();
        Serial.println("Network AP initialized");

    } else {

        Serial.println("Starting WiFi + Blynk mode...");
        bool wifiOk = wifi_hotspot_init();

        if (wifiOk) {
            Serial.println("WiFi initialized");
            blynk_init();
            Serial.println("Blynk initialized");
        } 
        else {
            Serial.println("WiFi failed. Falling back to Network (AP) mode...");
            useNetworkMode = true;   // ensure main loop uses network mode
            network_init();
            Serial.println("Network AP initialized");
        }
    }
}

void loop() {
    if (useNetworkMode) {
        network_loop();
    } else {
        blynk_run();
    }

    // Small pause before next cycle
    delay(500);
}
