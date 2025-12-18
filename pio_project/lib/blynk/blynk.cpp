#include "blynk.h"
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

// Credentials blynk
const char* BLYNK_AUTH_TOKEN = "[REDACTED_TOKEN]";

static String _authToken;
static unsigned long _lastReconnectAttempt = 0;
static const unsigned long RECONNECT_INTERVAL_MS = 5000;

void blynk_init_2() {
    _authToken = String(BLYNK_AUTH_TOKEN);
    Blynk.config(_authToken.c_str());
    
    // Try immediate connect (WiFi must already be connected)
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
    // Keep Blynk responsive and reconnect if needed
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

