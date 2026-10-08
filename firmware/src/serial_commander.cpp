#include "serial_commander.h"
#include <ArduinoJson.h>

SerialCommander commander;

SerialCommander::SerialCommander() {}

void SerialCommander::begin() {
    Serial.println("\n=======================================================");
    Serial.println("  GROWING CHAMBER GAS SAMPLER CONTROLLER (PCB V2)");
    Serial.println("  Firmware v" FIRMWARE_VERSION " | SENSE Lab Automation");
    Serial.println("=======================================================");
    Serial.println("Type 'HELP' for available serial commands.\n");
}

void SerialCommander::printHelp() {
    Serial.println("\n--- AVAILABLE COMMANDS ---");
    Serial.println("  START            - Start automated sampling cycle");
    Serial.println("  STOP             - Stop cycle & safely close all valves");
    Serial.println("  PAUSE            - Temporarily pause cycle & close valves");
    Serial.println("  RESUME           - Resume paused cycle");
    Serial.println("  STATUS           - Display current controller status");
    Serial.println("  JSON             - Dump machine-readable status in JSON");
    Serial.println("  VALVE <1..12>    - Manually open valve channel (1 to 12)");
    Serial.println("  VALVE 0          - Manually close all valves");
    Serial.println("  SET FLUSH <ch>   - Change flush valve channel (1 to 12)");
    Serial.println("  SET T_FLUSH <s > - Set flush duration in seconds");
    Serial.println("  SET T_SAMPLE <s> - Set sample duration in seconds");
    Serial.println("  SET T_REST <s>   - Set rest duration between rounds");
    Serial.println("  HELP             - Show this help message");
    Serial.println("---------------------------\n");
}

void SerialCommander::printStatus() {
    CycleConfig cfg = engine.getConfig();
    Serial.println("\n--- CONTROLLER STATUS ---");
    Serial.printf("  Hardware:        %s (MCP at 0x%02X)\n", HARDWARE_REVISION, valves.getI2CAddress());
    Serial.printf("  State:           %s\n", engine.getStateName());
    Serial.printf("  Active Valve:    %d (0 = none)\n", valves.getActiveValve());
    Serial.printf("  Chamber:         %d of %d\n", engine.getCurrentChamberNumber(), engine.getTotalActiveChambers());
    Serial.printf("  Round:           %lu\n", (unsigned long)engine.getCycleCount());
    Serial.printf("  Remaining Phase: %lu sec\n", (unsigned long)engine.getRemainingSeconds());
    Serial.println("  Configuration:");
    Serial.printf("    Flush Valve:   Channel %d\n", cfg.flushChannel);
    Serial.printf("    Flush Time:    %lu s\n", (unsigned long)cfg.flushDurationS);
    Serial.printf("    Sample Time:   %lu s\n", (unsigned long)cfg.sampleDurationS);
    Serial.printf("    Rest Time:     %lu s\n", (unsigned long)cfg.restDurationS);
    Serial.printf("    Active Mask:   0x%04X\n", cfg.activeChambersMask);
    Serial.println("-------------------------\n");
}

void SerialCommander::printJsonStatus() {
    CycleConfig cfg = engine.getConfig();
    JsonDocument doc;
    doc["state"] = engine.getStateName();
    doc["active_valve"] = valves.getActiveValve();
    doc["chamber"] = engine.getCurrentChamberNumber();
    doc["total_chambers"] = engine.getTotalActiveChambers();
    doc["round"] = engine.getCycleCount();
    doc["remaining_s"] = engine.getRemainingSeconds();
    doc["elapsed_s"] = engine.getElapsedPhaseSeconds();
    doc["total_s"] = engine.getTotalRunSeconds();

    char addrBuf[10];
    snprintf(addrBuf, sizeof(addrBuf), "0x%02X", valves.getI2CAddress());
    doc["i2c_addr"] = addrBuf;

    JsonObject c = doc["config"].to<JsonObject>();
    c["flush_channel"] = cfg.flushChannel;
    c["flush_s"] = cfg.flushDurationS;
    c["sample_s"] = cfg.sampleDurationS;
    c["rest_s"] = cfg.restDurationS;
    c["active_mask"] = cfg.activeChambersMask;

    serializeJson(doc, Serial);
    Serial.println();
}

void SerialCommander::update() {
    while (Serial.available()) {
        char c = (char)Serial.read();
        if (c == '\r') continue;
        if (c == '\n') {
            _inputBuffer.trim();
            if (_inputBuffer.length() > 0) {
                processCommand(_inputBuffer);
                _inputBuffer = "";
            }
        } else {
            if (_inputBuffer.length() < 120) {
                _inputBuffer += c;
            }
        }
    }
}

void SerialCommander::processCommand(const String& cmd) {
    String upper = cmd;
    upper.toUpperCase();

    if (upper == "HELP" || upper == "?") {
        printHelp();
    } else if (upper == "START") {
        if (engine.start()) {
            Serial.println("OK: Cycle started.");
        } else {
            Serial.println("ERROR: Could not start cycle. Verify active chambers.");
        }
    } else if (upper == "STOP") {
        engine.stop();
        Serial.println("OK: Cycle stopped. All valves closed.");
    } else if (upper == "PAUSE") {
        if (engine.pause()) {
            Serial.println("OK: Cycle paused.");
        } else {
            Serial.println("ERROR: Cycle not currently running.");
        }
    } else if (upper == "RESUME") {
        if (engine.resume()) {
            Serial.println("OK: Cycle resumed.");
        } else {
            Serial.println("ERROR: Cycle not paused.");
        }
    } else if (upper == "STATUS") {
        printStatus();
    } else if (upper == "JSON") {
        printJsonStatus();
    } else if (upper.startsWith("VALVE")) {
        int ch = upper.substring(5).toInt();
        if (ch == 0) {
            engine.manualCloseValves();
            Serial.println("OK: All valves closed.");
        } else if (ch >= 1 && ch <= TOTAL_VALVE_CHANNELS) {
            if (engine.manualOpenValve((uint8_t)ch)) {
                Serial.printf("OK: Valve %d opened.\n", ch);
            } else {
                Serial.println("ERROR: Cannot manually toggle valve while cycle is active. Stop cycle first.");
            }
        } else {
            Serial.println("ERROR: Valve channel must be between 1 and 12 (or 0 for close all).");
        }
    } else if (upper.startsWith("SET FLUSH")) {
        int ch = upper.substring(9).toInt();
        if (ch >= 1 && ch <= TOTAL_VALVE_CHANNELS) {
            CycleConfig cfg = engine.getConfig();
            cfg.flushChannel = (uint8_t)ch;
            engine.setConfig(cfg);
            Serial.printf("OK: Flush channel set to %d.\n", ch);
        } else {
            Serial.println("ERROR: Channel must be 1 to 12.");
        }
    } else if (upper.startsWith("SET T_FLUSH")) {
        long sec = upper.substring(11).toInt();
        if (sec >= 5) {
            CycleConfig cfg = engine.getConfig();
            cfg.flushDurationS = (uint32_t)sec;
            engine.setConfig(cfg);
            Serial.printf("OK: Flush duration set to %ld seconds.\n", sec);
        } else {
            Serial.println("ERROR: Duration must be >= 5 seconds.");
        }
    } else if (upper.startsWith("SET T_SAMPLE")) {
        long sec = upper.substring(12).toInt();
        if (sec >= 5) {
            CycleConfig cfg = engine.getConfig();
            cfg.sampleDurationS = (uint32_t)sec;
            engine.setConfig(cfg);
            Serial.printf("OK: Sample duration set to %ld seconds.\n", sec);
        } else {
            Serial.println("ERROR: Duration must be >= 5 seconds.");
        }
    } else if (upper.startsWith("SET T_REST")) {
        long sec = upper.substring(10).toInt();
        if (sec >= 0) {
            CycleConfig cfg = engine.getConfig();
            cfg.restDurationS = (uint32_t)sec;
            engine.setConfig(cfg);
            Serial.printf("OK: Rest duration set to %ld seconds.\n", sec);
        } else {
            Serial.println("ERROR: Duration must be >= 0 seconds.");
        }
    } else {
        Serial.printf("UNKNOWN COMMAND: '%s'. Type 'HELP' for command list.\n", cmd.c_str());
    }
}
