#include "physics_mode.h"
#include "config.h"
#include "multi_strip.h"
#include <math.h>

// Global physics state
BounceBall bounceBall;
PhysicsParams physicsParams;
PhysicsMode currentPhysicsMode = PHYSICS_BOUNCE_BALL;

void initPhysicsMode() {
  // Initialize physics parameters based on hardware configuration
  #if HARDWARE_TYPE == HARDWARE_CONFIG_DUAL_STRIP
    physicsParams.width = max(STRIP1_LENGTH, STRIP2_LENGTH);
    physicsParams.height = STRIP2_ENABLED ? 2.0f : 1.0f; // Simulated height for strips
  #else
    physicsParams.width = WIDTH;
    physicsParams.height = HEIGHT;
  #endif
  
  physicsParams.stepMs = PHYSICS_DEFAULT_STEP_MS;
  physicsParams.paused = false;
  physicsParams.ballSpeed = PHYSICS_DEFAULT_SPEED;
  physicsParams.damping = PHYSICS_DEFAULT_DAMPING;
  physicsParams.colorDrift = true;
  
  // Initialize bouncing ball
  initBounceBall();
  
  Serial.println(F("Physics mode initialized"));
  Serial.print(F("Virtual space: "));
  Serial.print(physicsParams.width);
  Serial.print(F(" x "));
  Serial.println(physicsParams.height);
}

void initBounceBall() {
  // Position ball in center of virtual space
  bounceBall.x = physicsParams.width * 0.5f;
  bounceBall.y = physicsParams.height * 0.5f;
  
  // Initial velocity (based on LED examples)
  bounceBall.vx = PHYSICS_DEFAULT_SPEED;
  bounceBall.vy = PHYSICS_DEFAULT_SPEED * 1.5f;
  
  // Visual properties
  bounceBall.radius = 2.0f;
  bounceBall.hue = 0;
  bounceBall.saturation = 255;
  bounceBall.brightness = 255;
  
  // Physics properties
  bounceBall.gravityEnabled = false;
  bounceBall.gravity = PHYSICS_DEFAULT_GRAVITY;
  bounceBall.lastUpdate = millis();
  
  Serial.println(F("Bouncing ball initialized"));
}

void updatePhysicsMode() {
  uint32_t now = millis();
  
  // Frame timing check
  static uint32_t lastFrame = 0;
  if (now - lastFrame < physicsParams.stepMs) {
    return;
  }
  lastFrame = now;
  
  // Update based on current mode
  switch (currentPhysicsMode) {
    case PHYSICS_BOUNCE_BALL:
      updateBounceBall();
      break;
    default:
      updateBounceBall();
      break;
  }
}

void updateBounceBall() {
  if (physicsParams.paused) return;
  
  uint32_t now = millis();
  float dt = (float)(now - bounceBall.lastUpdate);
  bounceBall.lastUpdate = now;
  
  // Apply gravity if enabled
  if (bounceBall.gravityEnabled) {
    bounceBall.vy += bounceBall.gravity * dt;
  }
  
  // Update position
  bounceBall.x += bounceBall.vx * dt;
  bounceBall.y += bounceBall.vy * dt;
  
  // Collision detection with boundaries (based on LED examples)
  bool collided = false;
  
  // Left/right walls
  if (bounceBall.x - bounceBall.radius < 0) {
    bounceBall.x = bounceBall.radius;
    bounceBall.vx = -bounceBall.vx * physicsParams.damping;
    collided = true;
  }
  if (bounceBall.x + bounceBall.radius > physicsParams.width - 1) {
    bounceBall.x = (physicsParams.width - 1) - bounceBall.radius;
    bounceBall.vx = -bounceBall.vx * physicsParams.damping;
    collided = true;
  }
  
  // Top/bottom walls
  if (bounceBall.y - bounceBall.radius < 0) {
    bounceBall.y = bounceBall.radius;
    bounceBall.vy = -bounceBall.vy * physicsParams.damping;
    collided = true;
  }
  if (bounceBall.y + bounceBall.radius > physicsParams.height - 1) {
    bounceBall.y = (physicsParams.height - 1) - bounceBall.radius;
    bounceBall.vy = -bounceBall.vy * physicsParams.damping;
    collided = true;
  }
  
  // Stop very small velocities to prevent drift
  if (fabsf(bounceBall.vx) < 0.0001f) bounceBall.vx = 0;
  if (fabsf(bounceBall.vy) < 0.0001f) bounceBall.vy = 0;
  
  // Color drift (like in LED examples)
  if (physicsParams.colorDrift) {
    bounceBall.hue += 120;
    if (bounceBall.hue >= 65535) bounceBall.hue = 0;
  }
  
  // Add some randomness on collision
  if (collided && random(100) < 10) {
    bounceBall.hue += random(5000, 15000);
  }
}

void renderPhysicsMode() {
  // Clear all strips
  multiStrip.clearAll();
  
  // Render based on current mode
  switch (currentPhysicsMode) {
    case PHYSICS_BOUNCE_BALL:
      renderBounceBall();
      break;
    default:
      renderBounceBall();
      break;
  }
  
  // Show the result
  multiStrip.showAll();
}

void renderBounceBall() {
  uint32_t ballColor = HSV16toRGB(bounceBall.hue, bounceBall.saturation, bounceBall.brightness);
  
  #if HARDWARE_TYPE == HARDWARE_CONFIG_DUAL_STRIP
    // For LED strips, map the 2D ball position to 1D strips
    uint16_t stripIndex, ledIndex;
    mapToLEDStrip(bounceBall.x, bounceBall.y, &stripIndex, &ledIndex);
    
    // Draw ball on appropriate strip
    if (stripIndex == 0 && ledIndex < STRIP1_LENGTH) {
      multiStrip.setStripPixel(1, ledIndex, ballColor);
      // Add some blur/trail effect
      if (ledIndex > 0) multiStrip.setStripPixel(1, ledIndex - 1, HSV16toRGB(bounceBall.hue, 200, 100));
      if (ledIndex < STRIP1_LENGTH - 1) multiStrip.setStripPixel(1, ledIndex + 1, HSV16toRGB(bounceBall.hue, 200, 100));
    } else if (stripIndex == 1 && ledIndex < STRIP2_LENGTH && multiStrip.hasStrip(2)) {
      multiStrip.setStripPixel(2, ledIndex, ballColor);
      // Add some blur/trail effect
      if (ledIndex > 0) multiStrip.setStripPixel(2, ledIndex - 1, HSV16toRGB(bounceBall.hue, 200, 100));
      if (ledIndex < STRIP2_LENGTH - 1) multiStrip.setStripPixel(2, ledIndex + 1, HSV16toRGB(bounceBall.hue, 200, 100));
    }
    
  #else
    // For LED matrix, use existing XY mapping
    // Draw filled circle (adapted from LED examples)
    float r = bounceBall.radius;
    float r2 = r * r;
    
    int minY = (int)floorf(bounceBall.y - r);
    if (minY < 0) minY = 0;
    int maxY = (int)ceilf(bounceBall.y + r);
    if (maxY >= HEIGHT) maxY = HEIGHT - 1;
    
    for (int y = minY; y <= maxY; y++) {
      float dy = (float)y - bounceBall.y;
      float dxmax2 = r2 - dy * dy;
      if (dxmax2 < 0) continue;
      
      float dxmax = sqrtf(dxmax2);
      int minX = (int)floorf(bounceBall.x - dxmax);
      if (minX < 0) minX = 0;
      int maxX = (int)ceilf(bounceBall.x + dxmax);
      if (maxX >= WIDTH) maxX = WIDTH - 1;
      
      for (int x = minX; x <= maxX; x++) {
        multiStrip.setXY(x, y, ballColor);
      }
    }
  #endif
}

void mapToLEDStrip(float x, float y, uint16_t* stripIndex, uint16_t* ledIndex) {
  // Map 2D coordinates to LED strip position
  // For dual strips, use Y to determine which strip, X for position
  
  *stripIndex = (uint16_t)(y >= 1.0f ? 1 : 0);
  *ledIndex = (uint16_t)clampFloat(x, 0, max(STRIP1_LENGTH, STRIP2_LENGTH) - 1);
}

uint32_t HSV16toRGB(uint16_t hue, uint8_t saturation, uint8_t brightness) {
  // Use the MultiStripController's HSV function
  return multiStrip.HSV16(hue, saturation, brightness);
}

float clampFloat(float value, float min, float max) {
  if (value < min) return min;
  if (value > max) return max;
  return value;
}

void setPhysicsMode(PhysicsMode mode) {
  currentPhysicsMode = mode;
  switch (mode) {
    case PHYSICS_BOUNCE_BALL:
      initBounceBall();
      break;
    default:
      initBounceBall();
      break;
  }
}

void resetBounceBall() {
  initBounceBall();
}