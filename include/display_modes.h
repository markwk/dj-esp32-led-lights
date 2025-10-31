#pragma once
#include <Arduino.h>

// Display mode functions
void drawRainbow();
void drawInwardArrows();
void drawText();
void drawBricks();
void updateBall();
void drawBall();
void resetBricks();

// Mode management
extern uint8_t MODE;
extern uint8_t lastMODE;

// Rainbow mode variables
extern uint16_t rainbowBaseHue;
extern uint8_t rainbowSat;
extern uint8_t rainbowVal;
extern float rainbowSpeed;
extern int8_t rainbowDir;

// Breakout game variables
extern bool bricks[][16];  // BRICK_ROWS x BRICK_COLS
extern float ballX, ballY;
extern float ballVX, ballVY;
extern uint32_t brickSeedHue;