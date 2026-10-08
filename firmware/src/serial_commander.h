#ifndef SERIAL_COMMANDER_H
#define SERIAL_COMMANDER_H

#include <Arduino.h>
#include "cycle_engine.h"
#include "valve_controller.h"

class SerialCommander {
public:
    SerialCommander();

    void begin();
    void update(); // Call in loop()

    void printHelp();
    void printStatus();
    void printJsonStatus();

private:
    String _inputBuffer;
    void processCommand(const String& cmd);
};

extern SerialCommander commander;

#endif // SERIAL_COMMANDER_H
