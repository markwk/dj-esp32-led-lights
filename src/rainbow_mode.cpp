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
    // Dramatic dual strip mode with complex wave patterns and bidirectional flow
    static uint16_t waveOffset1 = 0;
    static uint16_t waveOffset2 = 0;
    static uint32_t colorCycle = 0;
    uint32_t timeBase = millis();
    
    // Multiple wave speeds for complexity
    waveOffset1 += 3;  // Fast forward wave
    waveOffset2 -= 2;  // Slower reverse wave
    colorCycle += 150; // Color evolution
    
    for (int i = 0; i < STRIP1_LENGTH; i++) {
      // Complex wave combination with multiple frequencies
      float wave1 = sin((i / 8.0) + (timeBase / 600.0));           // Main wave
      float wave2 = sin((i / 3.0) + (timeBase / 400.0) + PI);      // Counter wave
      float wave3 = sin((i / 15.0) + (timeBase / 1200.0));         // Slow base wave
      
      // Combine waves for complex brightness patterns
      float combinedWave = (wave1 * 0.4 + wave2 * 0.3 + wave3 * 0.3);
      uint8_t brightness = (uint8_t)(140 + 80 * combinedWave);
      
      // Multi-layer hue calculation
      uint16_t baseHue = rainbowBaseHue + colorCycle;
      uint16_t positionHue = i * 2000;  // Position-based hue gradient
      uint16_t wave1Hue = (uint16_t)(waveOffset1 * 400 + wave1 * 8000);  // Forward wave
      uint16_t wave2Hue = (uint16_t)(waveOffset2 * 300 + wave2 * 6000);  // Reverse wave
      
      uint16_t finalHue = baseHue + positionHue + wave1Hue + wave2Hue;
      
      // Dynamic saturation for more color variance
      uint8_t saturation = (uint8_t)(200 + 50 * sin((i / 7.0) + (timeBase / 800.0)));
      
      uint32_t color1 = multiStrip.HSV16(finalHue, saturation, brightness);
      multiStrip.setStripPixel(1, i, color1);
    }
    
    // Second strip with different wave patterns and opposite flow
    if (multiStrip.hasStrip(2)) {
      for (int i = 0; i < STRIP2_LENGTH; i++) {
        // Different wave patterns for distinct look
        float wave1 = sin((i / 6.0) - (timeBase / 500.0));           // Reverse main wave
        float wave2 = cos((i / 4.0) + (timeBase / 350.0));           // Cosine for different phase
        float wave3 = sin((i / 12.0) - (timeBase / 900.0) + PI/2);   // Quarter phase offset
        
        float combinedWave = (wave1 * 0.5 + wave2 * 0.3 + wave3 * 0.2);
        uint8_t brightness = (uint8_t)(120 + 100 * combinedWave);
        
        // Reverse direction hue calculation
        uint16_t baseHue = rainbowBaseHue + colorCycle + 21845; // +120° base offset
        uint16_t positionHue = (STRIP2_LENGTH - i) * 1800;  // Reverse position gradient
        uint16_t wave1Hue = (uint16_t)(-waveOffset1 * 350 + wave1 * 7000);  // Reverse wave
        uint16_t wave2Hue = (uint16_t)(waveOffset2 * 450 + wave2 * 5000);   // Forward wave
        
        uint16_t finalHue = baseHue + positionHue + wave1Hue + wave2Hue;
        
        // Different saturation pattern
        uint8_t saturation = (uint8_t)(180 + 70 * cos((i / 5.0) - (timeBase / 700.0)));
        
        uint32_t color2 = multiStrip.HSV16(finalHue, saturation, brightness);
        multiStrip.setStripPixel(2, i, color2);
      }
    }
    
    // Add occasional bright sparkles for extra drama
    static uint32_t lastSparkle = 0;
    if (timeBase - lastSparkle > 100) {
      lastSparkle = timeBase;
      
      if (random(100) < 15) { // 15% chance
        int sparklePos = random(STRIP1_LENGTH);
        uint16_t sparkleHue = rainbowBaseHue + colorCycle + random(0, 20000);
        uint32_t sparkleColor = multiStrip.HSV16(sparkleHue, 100, 255);
        multiStrip.setStripPixel(1, sparklePos, sparkleColor);
      }
      
      if (multiStrip.hasStrip(2) && random(100) < 12) { // 12% chance
        int sparklePos = random(STRIP2_LENGTH);
        uint16_t sparkleHue = rainbowBaseHue + colorCycle + 32768 + random(0, 15000);
        uint32_t sparkleColor = multiStrip.HSV16(sparkleHue, 120, 255);
        multiStrip.setStripPixel(2, sparklePos, sparkleColor);
      }
    }
    
  #else
    // Enhanced matrix mode with diagonal waves
    static uint16_t matrixOffset = 0;
    
    for (uint8_t y = 0; y < HEIGHT; y++) {
      for (uint8_t x = 0; x < WIDTH; x++) {
        // Diagonal wave pattern
        uint16_t h = rainbowBaseHue + ((x + y) * 400) + matrixOffset;
        // Add subtle shimmer
        uint8_t shimmer = (uint8_t)(sin(millis() / 1000.0 + x * 0.3 + y * 0.2) * 20 + 20);
        setXY(x, y, HSV16(h, rainbowSat, rainbowVal + shimmer));
      }
    }
    
    matrixOffset += 200; // Smooth color flow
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