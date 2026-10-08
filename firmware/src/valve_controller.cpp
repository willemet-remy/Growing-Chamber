#include "valve_controller.h"
#include <Wire.h>

ValveController valves;

ValveController::ValveController()
    : _initialized(false), _i2cAddress(0), _activeValve(0) {}

int ValveController::scanI2C() {
    Serial.println("[ValveController] Scanning I2C bus for MCP23017...");
    for (uint8_t addr = 0x20; addr <= 0x27; addr++) {
        Wire.beginTransmission(addr);
        if (Wire.endTransmission() == 0) {
            Serial.printf("[ValveController] Found device at address 0x%02X\n", addr);
            return addr;
        }
    }
    return -1;
}

bool ValveController::begin() {
    Wire.begin();
    Wire.setClock(I2C_FREQ_HZ);

    int detectedAddr = scanI2C();
    if (detectedAddr < 0) {
        Serial.println("[ValveController] ERROR: No MCP23017 found on I2C bus!");
        _initialized = false;
        return false;
    }

    _i2cAddress = (uint8_t)detectedAddr;
    if (!_mcp.begin_I2C(_i2cAddress, &Wire)) {
        Serial.printf("[ValveController] ERROR: Failed to communicate with MCP23017 at 0x%02X\n", _i2cAddress);
        _initialized = false;
        return false;
    }

    // Configure all 16 pins as OUTPUT and set LOW (safe state)
    for (uint8_t pin = 0; pin < 16; pin++) {
        _mcp.pinMode(pin, OUTPUT);
        _mcp.digitalWrite(pin, LOW);
    }

    _activeValve = 0;
    _initialized = true;
    Serial.printf("[ValveController] Initialized successfully at I2C address 0x%02X\n", _i2cAddress);
    return true;
}

int8_t ValveController::getPhysicalPin(uint8_t channel) {
    if (channel < 1 || channel > TOTAL_VALVE_CHANNELS) {
        return -1;
    }
    return (int8_t)CHANNEL_TO_MCP_PIN[channel - 1];
}

bool ValveController::openValve(uint8_t channel) {
    if (!_initialized) {
        Serial.println("[ValveController] Cannot open valve: controller not initialized!");
        return false;
    }

    if (channel < 1 || channel > TOTAL_VALVE_CHANNELS) {
        Serial.printf("[ValveController] Invalid channel requested: %d\n", channel);
        return false;
    }

    int8_t pin = getPhysicalPin(channel);
    if (pin < 0) return false;

    // Safety Interlock: Turn OFF all outputs before turning ON new valve
    closeAllValves();

    // Energize requested valve
    _mcp.digitalWrite((uint8_t)pin, HIGH);
    _activeValve = channel;

    Serial.printf("[ValveController] Valve %d OPEN (MCP pin %d HIGH)\n", channel, pin);
    return true;
}

void ValveController::closeAllValves() {
    if (!_initialized) return;

    for (uint8_t i = 0; i < TOTAL_VALVE_CHANNELS; i++) {
        int8_t pin = getPhysicalPin(i + 1);
        if (pin >= 0) {
            _mcp.digitalWrite((uint8_t)pin, LOW);
        }
    }
    _activeValve = 0;
}

uint8_t ValveController::getActiveValve() const {
    return _activeValve;
}

bool ValveController::isValveOpen(uint8_t channel) const {
    return (_activeValve == channel);
}

bool ValveController::isInitialized() const {
    return _initialized;
}

uint8_t ValveController::getI2CAddress() const {
    return _i2cAddress;
}
