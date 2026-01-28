#include <Arduino.h>
#include "config.h"
#include "mcp_controller.h"
#include "wifi_hotspot.h"
#include "blynk_controller.h"
#include "network.h"
#include "pc_com.h"
// true => Network AP mode; false => WiFi+Blynk mode
static bool useNetworkMode = true;

void setup() {
    Serial.begin(115200);
    delay(2000); // wait for Serial monitor

    // Mode selection: Network AP or WiFi (Blynk)
    // User can type 'N' for Network (AP + web UI) or 'W' for WiFi+Blynk. Default is WiFi.
    Serial.println("Choose mode: Wifi+Blynk or Network AP web UI. Type W or N within 10s (default: N):");

    String mode = readSerialLine(3000, true, 0);
    mode.trim();
    char m = 0;
    if (mode.length() > 0) {
        m = mode.charAt(0);
        if (m >= 'A' && m <= 'Z') m += 32; // to lower
    }

    // Default: Network AP mode. If user types 'w' -> WiFi+Blynk mode.
   useNetworkMode = (m != 'w');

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

    // Initialize MCP 
    Serial.println("Initializing MCP...");
    mcpInit();
    Serial.println("MCP initialized");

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
