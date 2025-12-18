#include <Arduino.h>
#include "config.h"
#include "mcp_controller.h"
#include "wifi_hotspot.h"
#include "blynk_controller.h"

void setup() {
    Serial.begin(115200);
    delay(2000);

    // Wifi hotspot initiation
    Serial.println("Wifi initiation");
    wifi_hotspot_init();
    Serial.println("Wifi initialized");

    // Initiation MCP 
    Serial.println("Initiation");
    mcpInit();
    Serial.println("MCP initialized");

    // Initialize Blynk 
    blynk_init();
}

void loop() {
    // Run Blynk housekeeping
    blynk_run();
    // Small pause before next cycle
    delay(500);
}