#ifndef PC_COM_H
#define PC_COM_H

#include <Arduino.h>

String readSerialLine(unsigned long timeoutMs, bool echo, char maskChar);

#endif