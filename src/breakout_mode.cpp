#include "breakout_mode.h"
#include "config.h"
#include "led_matrix.h"
#include "multi_strip.h"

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
  #if HARDWARE_TYPE == HARDWARE_CONFIG_DUAL_STRIP
    // Dual strip mode: show remaining bricks as colored segments
    int totalBricks = BRICK_ROWS * BRICK_COLS;
    int remainingBricks = 0;
    
    // Count remaining bricks
    for (uint8_t r = 0; r < BRICK_ROWS; r++) {
      for (uint8_t c = 0; c < BRICK_COLS; c++) {
        if (bricks[r][c]) remainingBricks++;
      }
    }
    
    // Calculate how many LEDs to light based on remaining bricks
    int ledsToLight1 = map(remainingBricks, 0, totalBricks, 0, STRIP1_LENGTH);
    int ledsToLight2 = map(remainingBricks, 0, totalBricks, 0, STRIP2_LENGTH);
    
    // Color changes as fewer bricks remain (green -> yellow -> red)
    uint16_t hue;
    if (remainingBricks > totalBricks * 0.7) {
      hue = 21845; // Green
    } else if (remainingBricks > totalBricks * 0.3) {
      hue = 10922; // Yellow
    } else {
      hue = 0; // Red
    }
    
    // Add pulsing effect when few bricks remain
    uint8_t brightness = 200;
    if (remainingBricks < totalBricks * 0.2) {
      brightness = (uint8_t)(150 + 105 * sin((millis() / 200.0) * 2 * PI));
    }
    
    uint32_t brickColor = multiStrip.HSV16(hue, 255, brightness);
    
    // Light up LEDs representing remaining bricks
    for (int i = 0; i < STRIP1_LENGTH; i++) {
      if (i < ledsToLight1) {
        multiStrip.setStripPixel(1, i, brickColor);
      }
    }
    
    for (int i = 0; i < STRIP2_LENGTH; i++) {
      if (i < ledsToLight2) {
        multiStrip.setStripPixel(2, i, brickColor);
      }
    }
    
    // Add sparkle effect when hitting bricks
    static uint32_t lastHitTime = 0;
    static bool showSparkle = false;
    if (millis() - lastHitTime < 500) {
      showSparkle = true;
    } else {
      showSparkle = false;
    }
    
    if (showSparkle) {
      // Random sparkles on both strips
      for (int i = 0; i < 5; i++) {
        int pos1 = random(min(ledsToLight1, STRIP1_LENGTH));
        int pos2 = random(min(ledsToLight2, STRIP2_LENGTH));
        multiStrip.setStripPixel(1, pos1, multiStrip.RGB(255, 255, 255));
        multiStrip.setStripPixel(2, pos2, multiStrip.RGB(255, 255, 255));
      }
    }
    
  #else
    // Original matrix mode
    drawBricks();
    drawBall();
  #endif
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