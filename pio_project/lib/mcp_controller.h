#ifndef MCP_CONTROLLER_H
#define MCP_CONTROLLER_H

#include <Adafruit_MCP23X17.h>

void mcpInit();
void mcpWritePin(int pin, bool state);

#endif
