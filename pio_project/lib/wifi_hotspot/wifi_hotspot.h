#ifndef WIFI_HOTSPOT_H
#define WIFI_HOTSPOT_H

// Attempt to connect to a WiFi network interactively.
// Returns true on successful connection, false otherwise (no restart).
bool wifi_hotspot_init();
void wifi_hotspot_status();

#endif
