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

    for (int pin = 0; pin < 25; pin++) {
        Serial.print("Turning ON pin: ");
        Serial.println(pin);

        digitalWrite(ARDUINO_BLINK_PIN, HIGH);
        mcpWritePin(pin, HIGH);
        delay(2000);

        digitalWrite(ARDUINO_BLINK_PIN, LOW);
        mcpWritePin(pin, LOW);
        delay(500);
    }

    // Small pause before next cycle
    delay(1000);
}