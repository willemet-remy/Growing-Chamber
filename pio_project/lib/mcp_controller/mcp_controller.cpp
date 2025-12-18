#include "mcp_controller.h"
#include <Wire.h>

Adafruit_MCP23X17 mcp;

// Scan I2C bus for MCP23X17 devices and return the first address found, or -1 if none.
int scanI2C() {
    Serial.println("Scanning I2C bus for MCP23017 devices...");
    int deviceCount = 0;
    int firstAddr = -1;

    for (uint8_t addr = 0x20; addr <= 0x27; addr++) {
        Wire.beginTransmission(addr);
        if (Wire.endTransmission() == 0) {
            Serial.println("Found MCP23017 at address: 0x" + String(addr, HEX));
            if (firstAddr == -1) firstAddr = addr;
            deviceCount++;
        }
    }
    if (deviceCount == 0) {
        return -1;
    } else {
        return firstAddr;
    }
}

void mcpInit() {
    Wire.begin();

    // Scan for devices first and get address
    int addr = scanI2C();

    if (addr < 0) {
        Serial.println("No MCP device found. Restarting microcrontroller...");
        delay(2000);
        ESP.restart();
    }

    Serial.print("Initializing MCP at address 0x"); Serial.println(addr, HEX);
    if (!mcp.begin_I2C((uint8_t)addr)) {
        Serial.println("MCP23X17 initialization failed at that address! Restarting microcrontroller...");
        delay(2000);
        ESP.restart();
    }

    // Set all pins to OUTPUT and LOW
    for (int i = 0; i < 16; i++) {
        mcp.pinMode(i, OUTPUT);
        mcp.digitalWrite(i, LOW);
    }
    Serial.println("MCP initialized successfully");
}

void mcpWritePin(int pin, bool state) {
    Serial.println("MCP pin " + String(pin) + " state " + String(state));
    mcp.digitalWrite(pin, state);
}