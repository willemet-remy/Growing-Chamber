#include "mcp_controller.h"
#include <Wire.h>

Adafruit_MCP23X17 mcp;

// Scan I2C bus for MCP23X17 devices
void scanI2C() {
    Serial.println("Scanning I2C bus for MCP23017 devices...");
    int deviceCount = 0;
    
    for (uint8_t addr = 0x20; addr <= 0x27; addr++) {
        Wire.beginTransmission(addr);
        if (Wire.endTransmission() == 0) {
            Serial.println("Found MCP23017 at address: 0x" + String(addr, HEX));
            deviceCount++;
        }
    }
    
    if (deviceCount == 0) {
        Serial.println("ERROR: No MCP23X17 devices found!");
        Serial.println("Restarting ESP32...");
        delay(2000);
        ESP.restart();
    } else {
        Serial.println("Found " + String(deviceCount) + " MCP23017 device(s)");
    }
}

void mcpInit() {
    Wire.begin();
    
    // Scan for devices first
    scanI2C();

    // Initialize MCP at default address 0x20
    if (!mcp.begin_I2C(0x20)) {
        Serial.println("MCP23X17 initialization failed!");
        delay(2000);
        ESP.restart();
    }
    
    // Set all pins to LOW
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