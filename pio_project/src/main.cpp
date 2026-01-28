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
    Serial.print("Turning on ");
    mcpWritePin(0, HIGH);
    mcpWritePin(1, HIGH);
    mcpWritePin(2, HIGH);
    mcpWritePin(3, HIGH);
    mcpWritePin(4, HIGH);
    mcpWritePin(5, HIGH);
    mcpWritePin(6, HIGH);
    mcpWritePin(7, HIGH);
    delay(2000);
    mcpWritePin(0, LOW);
    mcpWritePin(1, LOW);
    mcpWritePin(2, LOW);
    mcpWritePin(3, LOW);
    mcpWritePin(4, LOW);
    mcpWritePin(5, LOW);
    mcpWritePin(6, LOW);
    mcpWritePin(7, LOW);
    delay(2000);
    // for (int pin = 0; pin < 2; pin++) {
        
    //     Serial.print("Turning ON pin: ");
    //     Serial.println(pin);
    //     mcpWritePin(pin, HIGH);
    //     delay(2000);
    //     Serial.print("Turning OFF pin: ");
    //     Serial.println(pin);
    //     mcpWritePin(pin, LOW);
    //     delay(2000);
    // }
}
