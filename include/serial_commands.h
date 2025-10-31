#pragma once
#include <Arduino.h>

// Serial command functions
void printHelp();
void handleSerial();

// Timing variables
extern bool autoCycle;
extern uint32_t cycleIntervalMs;
extern uint32_t lastModeSwitchMs;
extern uint16_t frameDelayMs;