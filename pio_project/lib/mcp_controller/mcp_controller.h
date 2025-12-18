#ifndef MCP_CONTROLLER_H
#define MCP_CONTROLLER_H

#include <Adafruit_MCP23X17.h>

// Initialize the MCP device (scans I2C for address and initializes the chip)
void mcpInit();

// Scan I2C and return the first found MCP23X17 address (0x20-0x27) or -1 if none.
int scanI2C();

void mcpWritePin(int pin, bool state);

#endif
