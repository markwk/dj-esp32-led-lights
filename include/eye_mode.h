#pragma once
#include <Arduino.h>

// Forward declaration
struct ModeContext;

// Eye mode variables
extern uint32_t eyeBlinkTimer;
extern uint32_t eyeBlinkInterval;
extern bool eyeIsBlinking;
extern uint8_t eyeBlinkPhase;
extern uint16_t eyeBaseHue;
extern uint8_t eyeBrightness;

// Eye mode functions
void initEyeMode();
void updateEyeMode();
void drawEyeMode();

// Helper functions
void drawEyeOnStrip(uint8_t stripIndex, uint16_t stripLength);
void drawEyeOnMatrix();
void drawSingleEye(uint8_t centerX, uint8_t centerY, uint8_t maxRadius);

// Natural eye animation functions
uint32_t generateNaturalBlinkInterval();
void updatePupilMovement(uint32_t now);
void updateEyeMovement(uint32_t now);
void startBlink(uint32_t now);
void updateBlinkAnimation(uint32_t now);

// Enhanced mode functions with motion context
void updateEyeMode(const ModeContext* context);
void drawEyeMode(const ModeContext* context);