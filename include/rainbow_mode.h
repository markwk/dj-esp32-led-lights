#pragma once
#include <Arduino.h>

// Forward declaration
struct ModeContext;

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

// Enhanced mode functions with motion context
void updateRainbowMode(const ModeContext* context);
void drawRainbowMode(const ModeContext* context);