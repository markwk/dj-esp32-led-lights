#pragma once
#include <Arduino.h>

// Rainbow mode variables
extern uint16_t rainbowBaseHue;
extern uint8_t rainbowSat;
extern uint8_t rainbowVal;
extern float rainbowSpeed;
extern int8_t rainbowDir;

// Rainbow mode functions
void initRainbowMode();
void updateRainbowMode();
void drawRainbowMode();