#ifndef WIFI_CREDENTIALS_EXAMPLE_H
#define WIFI_CREDENTIALS_EXAMPLE_H

// Optional credentials to connect the ESP32 to a local laboratory Wi-Fi network.
// If not used or if connection fails, the ESP32 operates as a standalone Access Point ("GrowingChamber-Valves").
// Copy this file to wifi_credentials.h and fill in your network credentials if needed.

#define STA_WIFI_ENABLED  false
#define STA_WIFI_SSID     "YOUR_LAB_WIFI_SSID"
#define STA_WIFI_PASSWORD "YOUR_LAB_WIFI_PASSWORD"

#endif // WIFI_CREDENTIALS_EXAMPLE_H
