#include <Arduino.h>
#include "config.h"
#include "valve_controller.h"
#include "cycle_engine.h"
#include "web_dashboard.h"
#include "serial_commander.h"

void setup() {
    Serial.begin(SERIAL_BAUD_RATE);
    delay(1500); // Allow USB-Serial connection to stabilize

    Serial.println("\n[System] Booting Growing Chamber Valve Controller...");

    // 1. Initialize MCP23017 Valve Controller
    if (!valves.begin()) {
        Serial.println("[System] WARNING: MCP23017 initialization failed!");
        Serial.println("[System] Check I2C wiring (SDA, SCL, 3.3V, GND) and DIP switch address.");
    } else {
        Serial.println("[System] Valve controller ready. All channels set to safe state (OFF).");
    }

    // 2. Initialize State Machine
    engine.begin();
    Serial.println("[System] Cycle engine initialized.");

    // 3. Initialize Embedded Web Dashboard & WiFi AP
    dashboard.begin();

    // 4. Initialize Serial CLI Commander
    commander.begin();

    Serial.println("[System] Setup complete. Ready for operation.");
}

void loop() {
    // 1. Advance sampling cycle state machine (non-blocking)
    engine.update();

    // 2. Handle HTTP client requests for Web Dashboard and REST API
    dashboard.update();

    // 3. Process incoming USB-Serial commands
    commander.update();

    // Brief yield to ESP32 RTOS background tasks
    delay(2);
}
