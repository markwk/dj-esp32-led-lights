#include "rainbow_mode.h"
#include "config.h"
#include "led_matrix.h"
#include "multi_strip.h"

// Rainbow mode variables
uint16_t rainbowBaseHue = 0;
uint8_t rainbowSat = 255;
uint8_t rainbowVal = 120;
float rainbowSpeed = 0.40f;
int8_t rainbowDir = 1;

void initRainbowMode() {
  rainbowBaseHue = 0;
  rainbowSat = 255;
  rainbowVal = 120;
  rainbowSpeed = 0.40f;
  rainbowDir = 1;
}

void updateRainbowMode() {
  rainbowBaseHue = (rainbowBaseHue + (uint16_t)(rainbowSpeed * 256 * rainbowDir)) % 65535;
}

void drawRainbowMode() {
  #if HARDWARE_TYPE == HARDWARE_CONFIG_DUAL_STRIP
    // Dual strip mode: flowing rainbow waves
    for (int i = 0; i < STRIP1_LENGTH; i++) {
      // Create a flowing rainbow wave with subtle differences per strip
      uint16_t h1 = (rainbowBaseHue + (i * 1400) + (uint16_t)(sin((millis() / 800.0) + (i / 15.0)) * 5000)) % 65535;
      uint32_t color1 = multiStrip.HSV16(h1, rainbowSat, rainbowVal);
      multiStrip.setStripPixel(1, i, color1);
    }
    
    for (int i = 0; i < STRIP2_LENGTH; i++) {
      // Second strip with slight phase offset for dynamic effect
      uint16_t h2 = (rainbowBaseHue + (i * 1200) + (uint16_t)(sin((millis() / 600.0) + (i / 12.0)) * 4000) + 10000) % 65535;
      uint32_t color2 = multiStrip.HSV16(h2, rainbowSat, rainbowVal);
      multiStrip.setStripPixel(2, i, color2);
    }
    
  #else
    // Original matrix mode
    for (uint8_t y = 0; y < HEIGHT; y++) {
      for (uint8_t x = 0; x < WIDTH; x++) {
        uint16_t h = (rainbowBaseHue + (x * 350) + (y * 180)) % 65535;
        setXY(x, y, HSV16(h, rainbowSat, rainbowVal));
      }
    }
  #endif
}

// Enhanced context-aware functions
void updateRainbowMode(const ModeContext* context) {
  // Motion-reactive speed and direction
  float motionSpeedMultiplier = 1.0f;
  if (context && context->motionDetected) {
    motionSpeedMultiplier = 3.0f; // 3x faster when motion detected
  } else if (context && context->timeSinceMotion < 5000) {
    // Gradual slowdown over 5 seconds after motion stops
    float fadeRatio = (5000.0f - context->timeSinceMotion) / 5000.0f;
    motionSpeedMultiplier = 1.0f + (2.0f * fadeRatio); // 1x to 3x speed
  }
  
  rainbowBaseHue = (rainbowBaseHue + (uint16_t)(rainbowSpeed * 256 * rainbowDir * motionSpeedMultiplier)) % 65535;
}

void drawRainbowMode(const ModeContext* context) {
  // Motion-reactive brightness and saturation
  uint8_t dynamicVal = rainbowVal;
  uint8_t dynamicSat = rainbowSat;
  
  if (context && context->motionDetected) {
    dynamicVal = min(255, rainbowVal + 80); // Brighter when motion detected
    dynamicSat = 255; // Full saturation on motion
  } else if (context && context->timeSinceMotion < 10000) {
    // Gradual fade over 10 seconds
    float fadeRatio = (10000.0f - context->timeSinceMotion) / 10000.0f;
    uint8_t bonusBrightness = (uint8_t)(60 * fadeRatio);
    dynamicVal = min(255, rainbowVal + bonusBrightness);
  }
  
  #if HARDWARE_TYPE == HARDWARE_CONFIG_DUAL_STRIP
    // Enhanced dual strip mode with motion reactivity
    uint32_t timeBase = context ? context->frameTime : millis();
    
    for (int i = 0; i < STRIP1_LENGTH; i++) {
      uint16_t h1 = (rainbowBaseHue + (i * 1400) + (uint16_t)(sin((timeBase / 800.0) + (i / 15.0)) * 5000)) % 65535;
      uint32_t color1 = multiStrip.HSV16(h1, dynamicSat, dynamicVal);
      multiStrip.setStripPixel(1, i, color1);
    }
    
    for (int i = 0; i < STRIP2_LENGTH; i++) {
      uint16_t h2 = (rainbowBaseHue + (i * 1200) + (uint16_t)(sin((timeBase / 600.0) + (i / 12.0)) * 4000) + 10000) % 65535;
      uint32_t color2 = multiStrip.HSV16(h2, dynamicSat, dynamicVal);
      multiStrip.setStripPixel(2, i, color2);
    }
    
    // Add sparkle effect when motion is detected
    if (context && context->motionDetected) {
      for (int sparkles = 0; sparkles < 3; sparkles++) {
        int pos1 = random(STRIP1_LENGTH);
        int pos2 = random(STRIP2_LENGTH);
        multiStrip.setStripPixel(1, pos1, multiStrip.RGB(255, 255, 255));
        multiStrip.setStripPixel(2, pos2, multiStrip.RGB(255, 255, 255));
      }
    }
    
  #else
    // Enhanced matrix mode
    for (uint8_t y = 0; y < HEIGHT; y++) {
      for (uint8_t x = 0; x < WIDTH; x++) {
        uint16_t h = (rainbowBaseHue + (x * 350) + (y * 180)) % 65535;
        setXY(x, y, HSV16(h, dynamicSat, dynamicVal));
      }
    }
  #endif
}