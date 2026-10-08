#ifndef VALVE_CONTROLLER_H
#define VALVE_CONTROLLER_H

#include <Arduino.h>
#include <Adafruit_MCP23X17.h>
#include "config.h"

class ValveController {
public:
    ValveController();

    // Initialize I2C and MCP23017. Scans 0x20..0x27 automatically.
    bool begin();

    // Safely energize a single valve channel (1 to 12).
    // Automatically enforces mutual exclusion (all other valves are closed first).
    bool openValve(uint8_t channel);

    // Immediately de-energize all valve outputs.
    void closeAllValves();

    // Returns the channel currently energized (1 to 12), or 0 if all are closed.
    uint8_t getActiveValve() const;

    // Check if a specific channel is currently open
    bool isValveOpen(uint8_t channel) const;

    // Returns whether the MCP23017 was successfully initialized
    bool isInitialized() const;

    // Returns the active I2C address of the MCP23017
    uint8_t getI2CAddress() const;

    // Translate logical channel (1..12) to physical MCP pin (0..15)
    static int8_t getPhysicalPin(uint8_t channel);

private:
    Adafruit_MCP23X17 _mcp;
    bool _initialized;
    uint8_t _i2cAddress;
    uint8_t _activeValve; // 0 = none, 1..12 = channel open

    int scanI2C();
};

extern ValveController valves;

#endif // VALVE_CONTROLLER_H
