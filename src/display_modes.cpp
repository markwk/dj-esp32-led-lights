#include "display_modes.h"
#include "config.h"
#include "led_matrix.h"
#include "multi_strip.h"
#include "motion_sensor.h"
#include "rainbow_mode.h"
#include "arrow_mode.h"
#include "text_mode.h"
#include "breakout_mode.h"
#include "eye_mode.h"
#include "physics_mode.h"

// Mode management
#if HARDWARE_TYPE == HARDWARE_CONFIG_MATRIX_32x16
uint8_t MODE = 5; // Default to eye mode for matrix board
#else
uint8_t MODE = 1; // 1=rainbow, 2=arrows, 3=text, 4=bricks, 5=eye, 6=physics (quad strip defaults to rainbow)
#endif
uint8_t lastMODE = 0;

// Debug mode
bool debugMode = false;

void initDisplayMode(uint8_t mode) {
  switch (mode) {
    case 1: initRainbowMode(); break;
    case 2: initArrowMode(); break;
    case 3: initTextMode(); break;
    case 4: initBreakoutMode(); break;
    case 5: initEyeMode(); break;
    case 6: initPhysicsMode(); break;
  }
}

void updateDisplayMode(uint8_t mode) {
  switch (mode) {
    case 1: updateRainbowMode(); break;
    case 2: updateArrowMode(); break;
    case 3: updateTextMode(); break;
    case 4: updateBreakoutMode(); break;
    case 5: updateEyeMode(); break;
    case 6: updatePhysicsMode(); break;
  }
}

void drawDisplayMode(uint8_t mode) {
  switch (mode) {
    case 1: drawRainbowMode(); break;
    case 2: drawArrowMode(); break;
    case 3: drawTextMode(); break;
    case 4: drawBreakoutMode(); break;
    case 5: drawEyeMode(); break;
    case 6: renderPhysicsMode(); break;
  }
}

void handleModeChange() {
  if (MODE != lastMODE) {
    clearAll();
    initDisplayMode(MODE);
    lastMODE = MODE;
  }
}

void runCurrentMode() {
  handleModeChange();
  
  // Create mode context for enhanced modes
  ModeContext context;
  context.strips = &multiStrip;
  context.motionDetected = isMotionDetected();
  context.timeSinceMotion = getTimeSinceMotion();
  context.debugMode = debugMode;
  context.frameTime = millis();
  context.isMatrixMode = multiStrip.getIsMatrixMode();
  
  // Use standard mode functions (motion detection disabled for now)
  updateDisplayMode(MODE);
  drawDisplayMode(MODE);
}

// Legacy function wrappers for backward compatibility
void drawRainbow() {
  updateRainbowMode();
  drawRainbowMode();
}

void drawInwardArrows() {
  updateArrowMode();
  drawArrowMode();
}

void drawText() {
  updateTextMode();
  drawTextMode();
}