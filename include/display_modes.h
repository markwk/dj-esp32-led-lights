#pragma once
#include <Arduino.h>

// Mode orchestration functions
void initDisplayMode(uint8_t mode);
void updateDisplayMode(uint8_t mode);
void drawDisplayMode(uint8_t mode);
void handleModeChange();
void runCurrentMode();

// Legacy compatibility functions
void drawRainbow();
void drawInwardArrows();
void drawText();

// Mode management
extern uint8_t MODE;
extern uint8_t lastMODE;