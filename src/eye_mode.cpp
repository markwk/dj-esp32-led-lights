#include "eye_mode.h"
#include "config.h"
#include "led_matrix.h"
#include "multi_strip.h"
#include <math.h>

// Eye mode variables
uint32_t eyeBlinkTimer = 0;
uint32_t eyeBlinkInterval = 3000; // Blink every 3 seconds
bool eyeIsBlinking = false;
uint8_t eyeBlinkPhase = 0; // 0=open, 1=closing, 2=closed, 3=opening
uint16_t eyeBaseHue = 43690; // Blue hue (43690 = 240 degrees)
uint8_t eyeBrightness = 180;

void initEyeMode() {
  eyeBlinkTimer = millis();
  eyeBlinkInterval = random(2000, 5000); // Random blink interval 2-5 seconds
  eyeIsBlinking = false;
  eyeBlinkPhase = 0;
  eyeBaseHue = random(65535); // Random eye hue
}

void updateEyeMode() {
  uint32_t now = millis();
  
  // Check if it's time to start blinking
  if (!eyeIsBlinking && (now - eyeBlinkTimer >= eyeBlinkInterval)) {
    eyeIsBlinking = true;
    eyeBlinkPhase = 1; // Start closing
    eyeBlinkTimer = now;
  }
  
  // Handle blink animation phases
  if (eyeIsBlinking) {
    static uint32_t lastPhaseChange = 0;
    
    if (now - lastPhaseChange >= 100) { // Change phase every 100ms
      lastPhaseChange = now;
      
      switch (eyeBlinkPhase) {
        case 1: // Closing
          eyeBlinkPhase = 2;
          break;
        case 2: // Closed - stay closed for a moment
          eyeBlinkPhase = 3;
          break;
        case 3: // Opening
          eyeBlinkPhase = 0;
          eyeIsBlinking = false;
          eyeBlinkTimer = now;
          eyeBlinkInterval = random(2000, 5000); // Next blink in 2-5 seconds
          break;
      }
    }
  }
}

void drawEyeMode() {
  #if HARDWARE_TYPE == HARDWARE_CONFIG_DUAL_STRIP
    // Dual strip mode: Each strip represents one eye
    drawEyeOnStrip(1, STRIP1_LENGTH);
    drawEyeOnStrip(2, STRIP2_LENGTH);
  #else
    // Matrix mode: Two eyes side by side
    drawEyeOnMatrix();
  #endif
}

void drawEyeOnStrip(uint8_t stripIndex, uint16_t stripLength) {
  // Clear the strip first
  for (uint16_t i = 0; i < stripLength; i++) {
    multiStrip.setStripPixel(stripIndex, i, 0);
  }
  
  // Calculate eye dimensions based on strip length
  uint16_t eyeCenter = stripLength / 2;
  uint16_t eyeRadius = min(stripLength / 4, 20); // Max radius of 20 LEDs
  
  // Adjust eye opening based on blink phase
  uint16_t currentRadius = eyeRadius;
  if (eyeBlinkPhase == 1) { // Closing
    currentRadius = eyeRadius / 2;
  } else if (eyeBlinkPhase == 2) { // Closed
    currentRadius = 1;
  } else if (eyeBlinkPhase == 3) { // Opening
    currentRadius = eyeRadius / 2;
  }
  
  // Draw the eye
  for (uint16_t i = 0; i < currentRadius; i++) {
    // Create gradient from center to edge
    uint8_t brightness = map(i, 0, currentRadius, eyeBrightness, eyeBrightness / 4);
    uint32_t color = multiStrip.HSV16(eyeBaseHue, 255, brightness);
    
    // Set pixels on both sides of center
    if (eyeCenter >= i) {
      multiStrip.setStripPixel(stripIndex, eyeCenter - i, color);
    }
    if (eyeCenter + i < stripLength) {
      multiStrip.setStripPixel(stripIndex, eyeCenter + i, color);
    }
  }
  
  // Add iris in the center
  if (currentRadius > 2 && eyeBlinkPhase != 2) {
    uint32_t irisColor = multiStrip.HSV16(eyeBaseHue + 10000, 255, 255);
    multiStrip.setStripPixel(stripIndex, eyeCenter, irisColor);
  }
}

void drawEyeOnMatrix() {
  // Draw two eyes on the matrix (left and right)
  drawSingleEye(8, 8, 6);   // Left eye
  drawSingleEye(24, 8, 6);  // Right eye
}

void drawSingleEye(uint8_t centerX, uint8_t centerY, uint8_t maxRadius) {
  // Adjust eye size based on blink phase
  uint8_t currentRadius = maxRadius;
  if (eyeBlinkPhase == 1) { // Closing
    currentRadius = maxRadius / 2;
  } else if (eyeBlinkPhase == 2) { // Closed - draw just a line
    for (int x = centerX - maxRadius; x <= centerX + maxRadius; x++) {
      if (x >= 0 && x < WIDTH) {
        setXY(x, centerY, HSV16(0, 0, 50)); // Dim white line
      }
    }
    return;
  } else if (eyeBlinkPhase == 3) { // Opening
    currentRadius = maxRadius / 2;
  }
  
  // Draw circular eye
  for (int y = centerY - currentRadius; y <= centerY + currentRadius; y++) {
    for (int x = centerX - currentRadius; x <= centerX + currentRadius; x++) {
      if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        // Calculate distance from center
        float distance = sqrt((x - centerX) * (x - centerX) + (y - centerY) * (y - centerY));
        
        if (distance <= currentRadius) {
          // Create gradient from center to edge
          uint8_t brightness = map(distance, 0, currentRadius, eyeBrightness, eyeBrightness / 4);
          uint32_t color = HSV16(eyeBaseHue, 200, brightness);
          
          // Special color for iris (center)
          if (distance <= 1.5) {
            color = HSV16(eyeBaseHue + 10000, 255, 255);
          }
          
          setXY(x, y, color);
        }
      }
    }
  }
}

// Enhanced context-aware functions
void updateEyeMode(const ModeContext* context) {
  // Motion-reactive blinking
  if (context && context->motionDetected) {
    // Blink more frequently when motion detected
    eyeBlinkInterval = random(500, 1500); // Quick blinks
    // Change eye color slightly
    eyeBaseHue = random(65535);
  } else if (context && context->timeSinceMotion < 10000) {
    // Gradual return to normal blinking
    float motionFactor = (10000.0f - context->timeSinceMotion) / 10000.0f;
    uint32_t minInterval = 500 + (uint32_t)(1500 * motionFactor);
    uint32_t maxInterval = 1500 + (uint32_t)(3500 * motionFactor);
    eyeBlinkInterval = random(minInterval, maxInterval);
  }
  
  updateEyeMode(); // Call the standard update function
}

void drawEyeMode(const ModeContext* context) {
  // Motion-reactive brightness
  uint8_t dynamicBrightness = eyeBrightness;
  
  if (context && context->motionDetected) {
    dynamicBrightness = min(255, eyeBrightness + 50); // Brighter when motion detected
  } else if (context && context->timeSinceMotion < 5000) {
    // Gradual fade
    float fadeRatio = (5000.0f - context->timeSinceMotion) / 5000.0f;
    uint8_t bonus = (uint8_t)(40 * fadeRatio);
    dynamicBrightness = min(255, eyeBrightness + bonus);
  }
  
  // Temporarily adjust brightness
  uint8_t originalBrightness = eyeBrightness;
  eyeBrightness = dynamicBrightness;
  
  drawEyeMode(); // Call the standard draw function
  
  // Restore original brightness
  eyeBrightness = originalBrightness;
}