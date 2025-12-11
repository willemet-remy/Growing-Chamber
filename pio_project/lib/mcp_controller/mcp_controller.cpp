#include "mcp_controller.h"
#include <Wire.h>

Adafruit_MCP23X17 mcp;

void mcpInit() {
    Wire.begin();

    mcp.begin_I2C();
    for (int i = 0; i < 16; i++) {
        mcp.pinMode(i, OUTPUT);
        mcp.digitalWrite(i, LOW);
    }
}

void mcpWritePin(int pin, bool state) {
    serial.println("MCP pin " + String(pin) + " state " + String(state));
    mcp.digitalWrite(pin, state);
}
