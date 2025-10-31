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
    // Advanced rainbow algorithm inspired by performance-modes-test
    uint32_t timeBase = millis();
    
    // Dynamic parameters that evolve over time
    rainbowBaseHue = (rainbowBaseHue + (uint16_t)(rainbowSpeed * 256 * rainbowDir)) % 65535;
    
    // Strip 1: Advanced diagonal phase pattern
    for (int i = 0; i < STRIP1_LENGTH; i++) {
      // Multi-frequency wave system from example code
      float phase = (i * 0.05f) + (timeBase * 0.001f); // Base phase
      
      // Three-layer wave combination for complexity
      float wave1 = sin(phase * 3.0f);                    // High frequency detail
      float wave2 = sin(phase * 1.2f + PI * 0.5f);        // Medium frequency flow
      float wave3 = cos(phase * 0.8f + PI);               // Low frequency base
      
      // Advanced color calculation with position-dependent phase
      uint16_t hue = rainbowBaseHue + 
                     (i * 350) +                         // Position gradient
                     (uint16_t)(wave1 * 8000) +          // Fast wave modulation
                     (uint16_t)(wave2 * 4000) +          // Medium wave modulation
                     (uint16_t)(wave3 * 2000);           // Slow wave base
      
      // Dynamic brightness with wave interference
      float brightnessFactor = 0.7f + 0.3f * (wave1 * 0.4f + wave2 * 0.4f + wave3 * 0.2f);
      uint8_t brightness = (uint8_t)(rainbowVal * brightnessFactor);
      
      // Variable saturation for color depth
      uint8_t saturation = (uint8_t)(200 + 55 * sin(phase * 2.5f + timeBase * 0.002f));
      
      multiStrip.setStripPixel(1, i, multiStrip.HSV16(hue, saturation, brightness));
    }
    
    // Strip 2: Counter-flowing pattern with different algorithm
    if (multiStrip.hasStrip(2)) {
      for (int i = 0; i < STRIP2_LENGTH; i++) {
        // Reverse flow pattern
        float phase = ((STRIP2_LENGTH - i) * 0.06f) - (timeBase * 0.0015f); // Reverse direction
        
        // Different wave combination for visual distinction
        float wave1 = cos(phase * 2.8f);                  // Primary wave
        float wave2 = sin(phase * 1.5f + PI * 0.75f);     // Secondary flow
        float wave3 = sin(phase * 0.6f + PI * 1.5f);      // Base undulation
        
        // Offset color space for complementary look
        uint16_t hue = rainbowBaseHue + 21845 +           // +120° base offset
                       (i * 280) +                        // Different gradient
                       (uint16_t)(wave1 * 6000) +         // Fast modulation
                       (uint16_t)(wave2 * 5000) +         // Medium modulation
                       (uint16_t)(wave3 * 3000);          // Slow base
        
        // Complementary brightness pattern
        float brightnessFactor = 0.65f + 0.35f * (wave1 * 0.5f + wave2 * 0.3f + wave3 * 0.2f);
        uint8_t brightness = (uint8_t)(rainbowVal * brightnessFactor);
        
        // Different saturation curve
        uint8_t saturation = (uint8_t)(180 + 75 * cos(phase * 2.0f - timeBase * 0.0025f));
        
        multiStrip.setStripPixel(2, i, multiStrip.HSV16(hue, saturation, brightness));
      }
    }
    
    // Enhanced sparkle system with controlled timing
    static uint32_t lastSparkleCheck = 0;
    if (timeBase - lastSparkleCheck > 80) { // Check every 80ms
      lastSparkleCheck = timeBase;
      
      // Strip 1 sparkles
      if (random(100) < 20) {
        int pos = random(STRIP1_LENGTH);
        uint16_t sparkleHue = rainbowBaseHue + random(0, 32768);
        uint32_t sparkleColor = multiStrip.HSV16(sparkleHue, 150, 255);
        multiStrip.setStripPixel(1, pos, sparkleColor);
      }
      
      // Strip 2 sparkles with different probability
      if (multiStrip.hasStrip(2) && random(100) < 18) {
        int pos = random(STRIP2_LENGTH);
        uint16_t sparkleHue = rainbowBaseHue + 32768 + random(0, 16384);
        uint32_t sparkleColor = multiStrip.HSV16(sparkleHue, 180, 255);
        multiStrip.setStripPixel(2, pos, sparkleColor);
      }
    }
    
  #else
    // Enhanced matrix mode with sophisticated diagonal flow
    uint32_t timeBase = millis();
    rainbowBaseHue = (rainbowBaseHue + (uint16_t)(rainbowSpeed * 256 * rainbowDir)) % 65535;
    
    for (uint8_t y = 0; y < HEIGHT; y++) {
      for (uint8_t x = 0; x < WIDTH; x++) {
        // Advanced diagonal phase calculation
        float phase = ((x + y) * 0.1f) + (timeBase * 0.001f);
        
        // Multi-layer wave system for visual depth
        float wave1 = sin(phase * 2.0f);
        float wave2 = cos(phase * 1.3f + PI * 0.3f);
        float wave3 = sin(phase * 0.7f + PI);
        
        // Complex hue calculation with position and wave modulation
        uint16_t hue = rainbowBaseHue + 
                       ((x + y) * 400) +                    // Diagonal gradient
                       (uint16_t)(wave1 * 3000) +           // Fast wave
                       (uint16_t)(wave2 * 2000) +           // Medium wave
                       (uint16_t)(wave3 * 1000);            // Slow base
        
        // Dynamic brightness based on wave interference
        float brightnessFactor = 0.8f + 0.2f * (wave1 * 0.4f + wave2 * 0.4f + wave3 * 0.2f);
        uint8_t brightness = (uint8_t)(rainbowVal * brightnessFactor);
        
        // Variable saturation for depth
        uint8_t saturation = (uint8_t)(rainbowSat * (0.9f + 0.1f * sin(phase * 1.5f)));
        
        setXY(x, y, HSV16(hue, saturation, brightness));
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