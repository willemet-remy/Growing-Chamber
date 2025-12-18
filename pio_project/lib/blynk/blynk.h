#ifndef BLYNK_H
#define BLYNK_H

#include <Arduino.h>

// Initialize Blynk connection.
void blynk_init_2();

// Call regularly from your main loop: handles running Blynk and reconnects when needed.
void blynk_run();

#endif 
