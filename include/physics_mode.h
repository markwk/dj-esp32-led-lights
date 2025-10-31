#pragma once

#include <Arduino.h>
#include <math.h>

// Physics simulation modes
enum PhysicsMode {
  PHYSICS_BOUNCE_BALL,
  PHYSICS_WAVE,
  PHYSICS_PARTICLE_SYSTEM
};

// Ball physics state
struct BounceBall {
  float x, y;           // Position (for LED strips, y is simulated as secondary dimension)
  float vx, vy;         // Velocity
  float radius;         // Ball radius
  uint16_t hue;         // Color hue
  uint8_t saturation;   // Color saturation
  uint8_t brightness;   // Color brightness
  bool gravityEnabled;  // Gravity simulation
  float gravity;        // Gravity acceleration
  uint32_t lastUpdate;  // Last update time
};

// Physics simulation parameters
struct PhysicsParams {
  float width, height;      // Virtual space dimensions
  uint16_t stepMs;          // Frame timing
  bool paused;              // Pause state
  float ballSpeed;          // Ball speed multiplier
  float damping;            // Collision damping factor
  bool colorDrift;          // Auto color cycling
};

// Global physics state
extern BounceBall bounceBall;
extern PhysicsParams physicsParams;
extern PhysicsMode currentPhysicsMode;

// Function declarations
void initPhysicsMode();
void updatePhysicsMode();
void renderPhysicsMode();
void setPhysicsMode(PhysicsMode mode);

// Bouncing ball specific functions
void initBounceBall();
void updateBounceBall();
void renderBounceBall();
void resetBounceBall();

// Utility functions
void mapToLEDStrip(float x, float y, uint16_t* stripIndex, uint16_t* ledIndex);
uint32_t HSV16toRGB(uint16_t hue, uint8_t saturation = 255, uint8_t brightness = 255);
float clampFloat(float value, float min, float max);

// Configuration
#define PHYSICS_DEFAULT_STEP_MS 20
#define PHYSICS_MIN_STEP_MS 5
#define PHYSICS_MAX_STEP_MS 100
#define PHYSICS_DEFAULT_SPEED 0.12f
#define PHYSICS_DEFAULT_GRAVITY 0.00045f
#define PHYSICS_DEFAULT_DAMPING 0.95f