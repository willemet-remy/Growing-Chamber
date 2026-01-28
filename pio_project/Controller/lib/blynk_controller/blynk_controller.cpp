#include "blynk_controller.h"
#include <BlynkSimpleEsp32.h>
#include "mcp_controller.h"

// Blynk credentials (keep secret in real project or use platformio build flags)
static const char* BLYNK_AUTH_TOKEN = "[REDACTED_TOKEN]";

static String _authToken;
static unsigned long _lastReconnectAttempt = 0;
static const unsigned long RECONNECT_INTERVAL_MS = 5000;

void blynk_init() {
    _authToken = String(BLYNK_AUTH_TOKEN);

    // The Blynk library requires BLYNK_TEMPLATE_ID and BLYNK_TEMPLATE_NAME to be defined
    // (we set them via build_flags in platformio.ini).

    Blynk.config(_authToken.c_str());

    if (Blynk.connected()) {
        Serial.println("Blynk already connected.");
    } else {
        Serial.println("Blynk: attempting to connect...");
        if (Blynk.connect(5000)) {
            Serial.println("Blynk connected.");
        } else {
            Serial.println("Blynk connect failed (will retry in loop())");
            _lastReconnectAttempt = millis();
        }
    }
}

void blynk_run() {
    if (Blynk.connected()) {
        Blynk.run();
    } else {
        unsigned long now = millis();
        if (now - _lastReconnectAttempt > RECONNECT_INTERVAL_MS) {
            Serial.println("Blynk: retrying connect...");
            if (Blynk.connect(3000)) {
                Serial.println("Blynk connected.");
            }
            _lastReconnectAttempt = now;
        }
    }
}

// Handle any virtual pin write that doesn't have a dedicated handler
BLYNK_WRITE_DEFAULT() {
    int vpin = request.pin; // Virtual pin number, e.g. 1 for V1

    // Map V1..V16 -> MCP pins 0..15
    if (vpin >= 0 && vpin <= 15) {
        int mcpPin = vpin ;

        // Determine boolean state from first parameter (widgets usually send 0 or 1)
        bool state = false;
        if (param.asInt() != 0) state = true;

        Serial.print("MCP pin activation: "); Serial.print(vpin);
        Serial.print(" pin status: "); Serial.println(state);

        mcpWritePin(mcpPin, state);
    } else {
        // Not one of the pins we handle here — keep a log for debugging
        Serial.print("Blynk: unhandled virtual pin V"); Serial.println(vpin);
    }
}

