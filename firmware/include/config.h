#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// ==============================================================================
// Hardware Configuration (SENSE PCB V2.0)
// ==============================================================================
#define HARDWARE_REVISION       "SENSE PCB V2.0"
#define FIRMWARE_VERSION        "2.0.0"

// Total number of valve outputs provided by PCB V2
#define TOTAL_VALVE_CHANNELS    12

// Default I2C bus pins for ESP32 (leave as default or customize if needed)
#define I2C_SDA_PIN             -1   // -1 uses default board SDA pin
#define I2C_SCL_PIN             -1   // -1 uses default board SCL pin
#define I2C_FREQ_HZ             100000

// On-board LED indicator (if present on controller board)
#if defined(LED_BUILTIN)
  #define STATUS_LED_PIN        LED_BUILTIN
#else
  #define STATUS_LED_PIN        -1
#endif

// Mapping: Logical Channel (1 to 12) -> MCP23017 Physical Pin (0 to 15)
// Traced from PCB V2 Schematic:
// Channels 1-4:  JST XH1-XH4  -> GPB3-GPB0 (MCP pins 11, 10, 9, 8)
// Channels 5-12: JST XH5-XH12 -> GPA7-GPA0 (MCP pins 7, 6, 5, 4, 3, 2, 1, 0)
static const uint8_t CHANNEL_TO_MCP_PIN[TOTAL_VALVE_CHANNELS] = {
    11, // Channel 1  -> GPB3 (JST XH1)
    10, // Channel 2  -> GPB2 (JST XH2)
    9,  // Channel 3  -> GPB1 (JST XH3)
    8,  // Channel 4  -> GPB0 (JST XH4)
    7,  // Channel 5  -> GPA7 (JST XH5)  [Default: Flush / Reference]
    6,  // Channel 6  -> GPA6 (JST XH6)  [Default: Chamber 1]
    5,  // Channel 7  -> GPA5 (JST XH7)  [Default: Chamber 2]
    4,  // Channel 8  -> GPA4 (JST XH8)  [Default: Chamber 3]
    3,  // Channel 9  -> GPA3 (JST XH9)  [Default: Chamber 4]
    2,  // Channel 10 -> GPA2 (JST XH10) [Default: Chamber 5]
    1,  // Channel 11 -> GPA1 (JST XH11) [Default: Chamber 6]
    0   // Channel 12 -> GPA0 (JST XH12) [Default: Chamber 7]
};

// ==============================================================================
// Default Sampling Cycle Configuration
// ==============================================================================
// Channel designated as the flush/zero/control line (1..12)
#define DEFAULT_FLUSH_CHANNEL           5

// Default durations in seconds
#define DEFAULT_FLUSH_DURATION_S        60    // Time to flush lines/analyzer between chambers
#define DEFAULT_SAMPLE_DURATION_S       180   // Time to sample each chamber
#define DEFAULT_REST_DURATION_S         0     // Idle delay between full cycle rounds (0 = continuous)
#define DEFAULT_MAX_CYCLES              0     // 0 = continuous infinite looping, >0 = stop after N rounds

// Default enabled chambers mask (bitmask for channels 1..12):
// By default, enable channels 6..12 as active chambers (Channels 5 is Flush)
// (1 << (ch - 1))
#define DEFAULT_ACTIVE_CHAMBERS_MASK    ( (1 << (6-1)) | (1 << (7-1)) | (1 << (8-1)) | \
                                          (1 << (9-1)) | (1 << (10-1)) | (1 << (11-1)) | (1 << (12-1)) )

// ==============================================================================
// Wireless & Web Interface Configuration
// ==============================================================================
#define WIFI_AP_SSID                    "GrowingChamber-Valves"
#define WIFI_AP_PASSWORD                ""  // Empty = Open AP for easy lab connection
#define WIFI_AP_CHANNEL                 1
#define WIFI_AP_MAX_CONNECTIONS         4

#define WEB_SERVER_PORT                 80
#define SERIAL_BAUD_RATE                115200

#endif // CONFIG_H
