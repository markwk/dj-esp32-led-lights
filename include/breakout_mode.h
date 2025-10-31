#pragma once
#include <Arduino.h>
#include "config.h"

// Breakout game variables
extern bool bricks[BRICK_ROWS][BRICK_COLS];
extern float ballX, ballY;
extern float ballVX, ballVY;
extern uint32_t brickSeedHue;

// Breakout mode functions
void initBreakoutMode();
void updateBreakoutMode();
void drawBreakoutMode();
void resetBricks();
void drawBricks();
void updateBall();
void drawBall();