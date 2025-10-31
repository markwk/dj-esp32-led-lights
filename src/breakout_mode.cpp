#include "breakout_mode.h"
#include "config.h"
#include "led_matrix.h"

// Breakout game variables
bool bricks[BRICK_ROWS][BRICK_COLS];
float ballX = WIDTH * 0.5f;
float ballY = HEIGHT - 3;
float ballVX = 0.65f;
float ballVY = -0.55f;
uint32_t brickSeedHue = 0;

void initBreakoutMode() {
  resetBricks();
}

void updateBreakoutMode() {
  updateBall();
}

void drawBreakoutMode() {
  drawBricks();
  drawBall();
}

void drawBricks() {
  for (uint8_t r = 0; r < BRICK_ROWS; r++) {
    for (uint8_t c = 0; c < BRICK_COLS; c++) {
      if (!bricks[r][c]) continue;
      uint16_t h = (brickSeedHue + (r * 1200 + c * 600)) % 65535;
      uint32_t col = HSV16(h, 240, 180);
      uint8_t x0 = c * BRICK_W, y0 = r * BRICK_H;
      for (uint8_t dy = 0; dy < BRICK_H; dy++)
        for (uint8_t dx = 0; dx < BRICK_W; dx++)
          setXY(x0 + dx, y0 + dy, col);
    }
  }
}

void updateBall() {
  // Move
  float nx = ballX + ballVX;
  float ny = ballY + ballVY;

  // Wall bounce
  if (nx < 1) { nx = 1; ballVX = -ballVX; }
  if (nx > WIDTH - 2) { nx = WIDTH - 2; ballVX = -ballVX; }
  if (ny < 1) { ny = 1; ballVY = -ballVY; }
  if (ny > HEIGHT - 2) { ny = HEIGHT - 2; ballVY = -fabs(ballVY); } // bounce upward from bottom

  // Brick collision (check cell the center moves into)
  uint8_t cellX = (uint8_t)roundf(nx);
  uint8_t cellY = (uint8_t)roundf(ny);
  if (cellY < BRICK_ROWS * BRICK_H) {
    uint8_t bc = cellX / BRICK_W;
    uint8_t br = cellY / BRICK_H;
    if (br < BRICK_ROWS && bc < BRICK_COLS && bricks[br][bc]) {
      bricks[br][bc] = false;           // knock it out
      ballVY = -ballVY;                 // simple bounce
      ny = ballY + ballVY;              // apply after bounce
    }
  }

  ballX = nx; ballY = ny;
}

void drawBall() {
  uint32_t c = RGB(255, 255, 200);
  setXY((uint8_t)roundf(ballX), (uint8_t)roundf(ballY), c);
}

void resetBricks() {
  for (uint8_t r = 0; r < BRICK_ROWS; r++)
    for (uint8_t c = 0; c < BRICK_COLS; c++)
      bricks[r][c] = true;
  brickSeedHue = (millis() / 10) % 65535;
  ballX = WIDTH * 0.5f;
  ballY = HEIGHT - 3;
  ballVX = 0.75f; ballVY = -0.60f;
}