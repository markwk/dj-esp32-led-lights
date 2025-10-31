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

// Pupil movement variables
float pupilX = 0.0; // Pupil offset from center (-1.0 to 1.0)
float pupilY = 0.0;
float targetPupilX = 0.0;
float targetPupilY = 0.0;
uint32_t pupilMoveTimer = 0;
uint32_t pupilMoveInterval = 2000; // Change pupil direction every 2 seconds
float pupilMoveSpeed = 0.05; // How fast pupils move to target

// Physical eye movement variables  
float eyeOffsetX = 0.0; // Eye position offset (-1.0 to 1.0)
float targetEyeOffsetX = 0.0;
uint32_t eyeMoveTimer = 0;
uint32_t eyeMoveInterval = 4000; // Change eye position every 4 seconds
float eyeMoveSpeed = 0.03; // Slower than pupil movement

// Natural blinking variables
uint32_t nextBlinkTime = 0;
uint32_t blinkPhaseTimer = 0;
bool usingNaturalBlink = true;

void initEyeMode() {
  uint32_t now = millis();
  
  // Initialize blinking with natural timing
  eyeBlinkTimer = now;
  eyeIsBlinking = false;
  eyeBlinkPhase = 0;
  nextBlinkTime = now + generateNaturalBlinkInterval();
  
  // Initialize pupil movement
  pupilX = 0.0;
  pupilY = 0.0;
  targetPupilX = 0.0;
  targetPupilY = 0.0;
  pupilMoveTimer = now;
  pupilMoveInterval = random(1500, 4000); // Random pupil movement
  
  // Initialize physical eye movement
  eyeOffsetX = 0.0;
  targetEyeOffsetX = 0.0;
  eyeMoveTimer = now;
  eyeMoveInterval = random(3000, 6000); // Random eye movement
  
  // More natural eye colors - blue, green, brown, hazel
  uint16_t naturalEyeColors[] = {
    43690, // Blue (240 degrees)
    21845, // Green (120 degrees) 
    5461,  // Brown (30 degrees)
    7280   // Hazel (40 degrees)
  };
  eyeBaseHue = naturalEyeColors[random(4)];
}

// Generate more natural blink intervals (humans blink 15-20 times per minute)
uint32_t generateNaturalBlinkInterval() {
  // Base interval: 3-4 seconds (natural rate)
  uint32_t baseInterval = random(3000, 4000);
  
  // Sometimes add longer pauses (up to 8 seconds)
  if (random(100) < 20) { // 20% chance of longer pause
    baseInterval += random(2000, 4000);
  }
  
  // Sometimes cluster blinks (double/triple blinks)
  if (random(100) < 15) { // 15% chance of quick follow-up blink
    baseInterval = random(200, 800);
  }
  
  return baseInterval;
}

void updateEyeMode() {
  uint32_t now = millis();
  
  // Update pupil movement
  updatePupilMovement(now);
  
  // Update physical eye movement
  updateEyeMovement(now);
  
  // Natural blinking system
  if (!eyeIsBlinking && now >= nextBlinkTime) {
    startBlink(now);
  }
  
  // Handle blink animation phases with more natural timing
  if (eyeIsBlinking) {
    updateBlinkAnimation(now);
  }
}

void updatePupilMovement(uint32_t now) {
  // Change pupil target direction periodically
  if (now - pupilMoveTimer >= pupilMoveInterval) {
    // Generate new target position (sometimes center, sometimes off-center)
    if (random(100) < 30) { // 30% chance to look at center
      targetPupilX = 0.0;
      targetPupilY = 0.0;
    } else {
      // Look in a random direction with varying intensity
      float angle = random(0, 628) / 100.0; // Random angle in radians
      float distance = random(20, 80) / 100.0; // Random distance (0.2 to 0.8)
      targetPupilX = cos(angle) * distance;
      targetPupilY = sin(angle) * distance;
    }
    
    pupilMoveTimer = now;
    pupilMoveInterval = random(1500, 5000); // Next movement in 1.5-5 seconds
  }
  
  // Smoothly move pupils toward target
  float deltaX = targetPupilX - pupilX;
  float deltaY = targetPupilY - pupilY;
  
  if (abs(deltaX) > 0.01 || abs(deltaY) > 0.01) {
    pupilX += deltaX * pupilMoveSpeed;
    pupilY += deltaY * pupilMoveSpeed;
    
    // Clamp to valid range
    pupilX = constrain(pupilX, -1.0, 1.0);
    pupilY = constrain(pupilY, -1.0, 1.0);
  }
}

void updateEyeMovement(uint32_t now) {
  // Change eye position target periodically
  if (now - eyeMoveTimer >= eyeMoveInterval) {
    // Generate new target eye position (sometimes center, sometimes left/right)
    if (random(100) < 40) { // 40% chance to look at center
      targetEyeOffsetX = 0.0;
    } else {
      // Look left or right with varying intensity
      targetEyeOffsetX = random(-60, 61) / 100.0; // -0.6 to 0.6 range
    }
    
    eyeMoveTimer = now;
    eyeMoveInterval = random(3000, 7000); // Next movement in 3-7 seconds
  }
  
  // Smoothly move eyes toward target
  float deltaX = targetEyeOffsetX - eyeOffsetX;
  
  if (abs(deltaX) > 0.01) {
    eyeOffsetX += deltaX * eyeMoveSpeed;
    eyeOffsetX = constrain(eyeOffsetX, -1.0, 1.0);
  }
}

void startBlink(uint32_t now) {
  eyeIsBlinking = true;
  eyeBlinkPhase = 1; // Start closing
  blinkPhaseTimer = now;
  
  // More natural blink timing - varies slightly
  eyeBlinkInterval = random(80, 120); // Closing takes 80-120ms
}

void updateBlinkAnimation(uint32_t now) {
  uint32_t elapsed = now - blinkPhaseTimer;
  
  switch (eyeBlinkPhase) {
    case 1: // Closing
      if (elapsed >= eyeBlinkInterval) {
        eyeBlinkPhase = 2;
        blinkPhaseTimer = now;
        eyeBlinkInterval = random(40, 80); // Closed for 40-80ms
      }
      break;
      
    case 2: // Closed - stay closed briefly
      if (elapsed >= eyeBlinkInterval) {
        eyeBlinkPhase = 3;
        blinkPhaseTimer = now;
        eyeBlinkInterval = random(100, 150); // Opening takes 100-150ms
      }
      break;
      
    case 3: // Opening
      if (elapsed >= eyeBlinkInterval) {
        eyeBlinkPhase = 0;
        eyeIsBlinking = false;
        nextBlinkTime = now + generateNaturalBlinkInterval();
      }
      break;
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
  
  // Calculate eye dimensions based on strip length - make eyes bigger
  uint16_t eyeCenter = stripLength / 2;
  uint16_t eyeRadius = min(stripLength / 3, 25); // Bigger: 1/3 of strip, max 25 LEDs
  
  // Add physical eye movement for strips
  float eyeOffset = eyeOffsetX * (stripLength * 0.1); // Move up to 10% of strip length
  eyeCenter = constrain(eyeCenter + (int)eyeOffset, eyeRadius, stripLength - eyeRadius - 1);
  
  // Adjust eye opening based on blink phase
  uint16_t currentRadius = eyeRadius;
  if (eyeBlinkPhase == 1) { // Closing
    currentRadius = eyeRadius * 0.6;
  } else if (eyeBlinkPhase == 2) { // Closed
    currentRadius = 1;
  } else if (eyeBlinkPhase == 3) { // Opening
    currentRadius = eyeRadius * 0.8;
  }
  
  // Calculate pupil position (for strip, only X movement matters)
  float pupilOffset = pupilX * (eyeRadius * 0.5); // Pupil can move within 50% of eye radius
  int pupilCenter = eyeCenter + (int)pupilOffset;
  
  // Clamp pupil to valid strip range
  pupilCenter = constrain(pupilCenter, 1, stripLength - 2);
  
  // Draw the white eyeball base
  for (uint16_t i = 0; i < currentRadius; i++) {
    // Create white gradient from center to edge
    uint8_t brightness = map(i, 0, currentRadius, 255, 180);
    uint32_t color = multiStrip.HSV16(0, 0, brightness); // White base
    
    // Set pixels on both sides of center
    if (eyeCenter >= i) {
      multiStrip.setStripPixel(stripIndex, eyeCenter - i, color);
    }
    if (eyeCenter + i < stripLength) {
      multiStrip.setStripPixel(stripIndex, eyeCenter + i, color);
    }
  }
  
  // Add moving iris/pupil with natural colors
  if (currentRadius > 3 && eyeBlinkPhase != 2) {
    // Pupil (black center)
    uint32_t pupilColor = multiStrip.HSV16(0, 0, 20);
    multiStrip.setStripPixel(stripIndex, pupilCenter, pupilColor);
    
    // Iris around pupil (colored)
    uint32_t irisColor = multiStrip.HSV16(eyeBaseHue, 255, 200);
    if (pupilCenter > 0) {
      multiStrip.setStripPixel(stripIndex, pupilCenter - 1, irisColor);
    }
    if (pupilCenter < stripLength - 1) {
      multiStrip.setStripPixel(stripIndex, pupilCenter + 1, irisColor);
    }
    
    // Outer iris ring
    uint32_t outerIrisColor = multiStrip.HSV16(eyeBaseHue, 200, 160);
    if (pupilCenter > 1) {
      multiStrip.setStripPixel(stripIndex, pupilCenter - 2, outerIrisColor);
    }
    if (pupilCenter < stripLength - 2) {
      multiStrip.setStripPixel(stripIndex, pupilCenter + 2, outerIrisColor);
    }
    
    // Add a bright reflection spot
    if (pupilCenter > 0) {
      uint32_t reflectionColor = multiStrip.HSV16(0, 0, 255); // Bright white
      multiStrip.setStripPixel(stripIndex, pupilCenter - 1, reflectionColor);
    }
  }
}

void drawEyeOnMatrix() {
  // Calculate eye positions with physical movement
  float leftEyeX = 8 + (eyeOffsetX * 3);   // Move up to 3 pixels left/right
  float rightEyeX = 24 + (eyeOffsetX * 3);
  
  // Draw two bigger eyes on the matrix (left and right)
  drawSingleEye((uint8_t)leftEyeX, 8, 8);   // Left eye - bigger radius (8 instead of 6)
  drawSingleEye((uint8_t)rightEyeX, 8, 8);  // Right eye - bigger radius (8 instead of 6)
}

void drawSingleEye(uint8_t centerX, uint8_t centerY, uint8_t maxRadius) {
  // Adjust eye size based on blink phase
  uint8_t currentRadius = maxRadius;
  if (eyeBlinkPhase == 1) { // Closing
    currentRadius = maxRadius * 0.6; // Less dramatic closing
  } else if (eyeBlinkPhase == 2) { // Closed - draw just a line
    for (int x = centerX - maxRadius; x <= centerX + maxRadius; x++) {
      if (x >= 0 && x < WIDTH) {
        setXY(x, centerY, HSV16(0, 0, 40)); // Dim eyelid line
      }
    }
    return;
  } else if (eyeBlinkPhase == 3) { // Opening
    currentRadius = maxRadius * 0.8; // Gradual opening
  }
  
  // Calculate pupil position with movement
  float pupilOffsetX = pupilX * (maxRadius * 0.5); // Pupils can move within 50% of eye radius
  float pupilOffsetY = pupilY * (maxRadius * 0.5);
  float pupilCenterX = centerX + pupilOffsetX;
  float pupilCenterY = centerY + pupilOffsetY;
  
  // Draw circular eye with white base and colored iris
  for (int y = centerY - currentRadius; y <= centerY + currentRadius; y++) {
    for (int x = centerX - currentRadius; x <= centerX + currentRadius; x++) {
      if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        // Calculate distance from eye center
        float distanceFromCenter = sqrt((x - centerX) * (x - centerX) + (y - centerY) * (y - centerY));
        
        if (distanceFromCenter <= currentRadius) {
          // Start with white eyeball base
          uint8_t brightness = map(distanceFromCenter, 0, currentRadius, 255, 180);
          uint32_t color = HSV16(0, 0, brightness); // White base
          
          // Calculate distance from moving pupil center
          float distanceFromPupil = sqrt((x - pupilCenterX) * (x - pupilCenterX) + (y - pupilCenterY) * (y - pupilCenterY));
          
          // Draw iris (larger colored area around pupil)
          if (distanceFromPupil <= 3.5) {
            if (distanceFromPupil <= 1.2) {
              // Pupil (black center)
              color = HSV16(0, 0, 20); // Very dark pupil
            } else if (distanceFromPupil <= 2.8) {
              // Main iris (colored)
              uint8_t irisBrightness = map(distanceFromPupil, 1.2, 2.8, 220, 160);
              color = HSV16(eyeBaseHue, 255, irisBrightness);
            } else {
              // Outer iris ring (slightly darker)
              color = HSV16(eyeBaseHue, 200, 140);
            }
          }
          
          // Add corneal light reflection for realism
          float reflectionX = pupilCenterX - 0.8;
          float reflectionY = pupilCenterY - 0.8;
          float distanceFromReflection = sqrt((x - reflectionX) * (x - reflectionX) + (y - reflectionY) * (y - reflectionY));
          if (distanceFromReflection <= 0.8) {
            color = HSV16(0, 0, 255); // Bright white reflection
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