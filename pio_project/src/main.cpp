#include <Arduino.h>
#include "config.h"
#include "mcp_controller.h"

void setup() {
    Serial.begin(115200);
    delay(2000);

    Serial.println("Initiation");
    mcpInit();
    Serial.println("MCP initialized");
}

void loop() {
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
}
