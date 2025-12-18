#include "blynk_controller.h"
#include <BlynkSimpleEsp32.h>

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

