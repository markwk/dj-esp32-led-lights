#include "display_modes.h"
#include "config.h"
#include "led_matrix.h"
#include "rainbow_mode.h"
#include "arrow_mode.h"
#include "text_mode.h"
#include "breakout_mode.h"

// Mode management
uint8_t MODE = 1; // 1=rainbow, 2=arrows, 3=text, 4=bricks
uint8_t lastMODE = 0;

void initDisplayMode(uint8_t mode) {
  switch (mode) {
    case 1: initRainbowMode(); break;
    case 2: initArrowMode(); break;
    case 3: initTextMode(); break;
    case 4: initBreakoutMode(); break;
  }
}

void updateDisplayMode(uint8_t mode) {
  switch (mode) {
    case 1: updateRainbowMode(); break;
    case 2: updateArrowMode(); break;
    case 3: updateTextMode(); break;
    case 4: updateBreakoutMode(); break;
  }
}

void drawDisplayMode(uint8_t mode) {
  switch (mode) {
    case 1: drawRainbowMode(); break;
    case 2: drawArrowMode(); break;
    case 3: drawTextMode(); break;
    case 4: drawBreakoutMode(); break;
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