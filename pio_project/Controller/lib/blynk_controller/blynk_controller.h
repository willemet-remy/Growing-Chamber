#ifndef BLYNK_CONTROL_H
#define BLYNK_CONTROL_H

#include <Arduino.h>

// Initialize Blynk (WiFi is expected to be already connected)
void blynk_init();

// Call regularly from loop
void blynk_run();

#endif 