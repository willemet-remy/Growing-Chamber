#ifndef WIFI_HOTSPOT_H
#define WIFI_HOTSPOT_H
#include <WiFi.h>
#include "pc_com.h"

// Attempt to connect to a WiFi network interactively.
// Returns true on successful connection, false otherwise (no restart).
bool wifi_hotspot_init();
void wifi_hotspot_status();
#endif
