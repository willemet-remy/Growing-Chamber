#include "pc_com.h"

String readSerialLine(unsigned long timeoutMs = 15000, bool echo = false, char maskChar = 0) {
    String s;
    unsigned long start = millis();
    while (millis() - start < timeoutMs) {
        while (Serial.available()) {
            char c = (char)Serial.read();
            if (c == '\r') continue; // ignore
            if (c == '\n') {
                Serial.println();
                return s;
            }
            s += c;
            if (maskChar) {
                Serial.print(maskChar);
            } else if (echo) {
                Serial.print(c);
            }
        }
        delay(10);
    }
    Serial.println();
    return s;
}