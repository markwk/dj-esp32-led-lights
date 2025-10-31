#include "display_modes.h"
#include "config.h"
#include "led_matrix.h"
#include "font.h"

// Mode management
uint8_t MODE = 1; // 1=rainbow, 2=arrows, 3=text, 4=bricks
uint8_t lastMODE = 0;

// Rainbow mode variables
uint16_t rainbowBaseHue = 0;
uint8_t rainbowSat = 255;
uint8_t rainbowVal = 120;
float rainbowSpeed = 0.40f;
int8_t rainbowDir = 1;

// Breakout game variables
bool bricks[BRICK_ROWS][BRICK_COLS];
float ballX = WIDTH * 0.5f;
float ballY = HEIGHT - 3;
float ballVX = 0.65f;
float ballVY = -0.55f;
uint32_t brickSeedHue = 0;

void drawRainbow(){
  rainbowBaseHue = (rainbowBaseHue + (uint16_t)(rainbowSpeed * 256 * rainbowDir)) % 65535;
  for (uint8_t y=0; y<HEIGHT; y++){
    for (uint8_t x=0; x<WIDTH; x++){
      uint16_t h = (rainbowBaseHue + (x*350) + (y*180)) % 65535;
      setXY(x,y, HSV16(h, rainbowSat, rainbowVal));
    }
  }
}

void drawInwardArrows(){
  uint32_t arrowColor = HSV16((millis() / 30) % 65535, 255, 200);
  
  // Simple arrows for now - just two triangles pointing inward
  // Left arrow (pointing right)
  for (int y = 6; y <= 10; y++) {
    setXY(4, y, arrowColor);
    setXY(6, y, arrowColor);
  }
  setXY(8, 8, arrowColor);
  
  // Right arrow (pointing left)  
  for (int y = 6; y <= 10; y++) {
    setXY(27, y, arrowColor);
    setXY(25, y, arrowColor);
  }
  setXY(23, 8, arrowColor);
}

void drawText(){
  String text = "HELLO";
  uint32_t color = HSV16(43690, 255, 200); // Cyan color
  
  int textWidth = text.length() * 6 - 1; // 5*6-1 = 29 pixels
  int x = (WIDTH - textWidth) / 2;       // (32-29)/2 = 1.5 -> 1
  int y = (HEIGHT - 7) / 2;              // (16-7)/2 = 4.5 -> 4
  
  drawText5x7(x, y, text, color);
}

void drawBricks(){
  for (uint8_t r=0; r<BRICK_ROWS; r++){
    for (uint8_t c=0; c<BRICK_COLS; c++){
      if (!bricks[r][c]) continue;
      uint16_t h = (brickSeedHue + (r*1200 + c*600)) % 65535;
      uint32_t col = HSV16(h, 240, 180);
      uint8_t x0 = c*BRICK_W, y0 = r*BRICK_H;
      for (uint8_t dy=0; dy<BRICK_H; dy++)
        for (uint8_t dx=0; dx<BRICK_W; dx++)
          setXY(x0+dx, y0+dy, col);
    }
  }
}

void updateBall(){
  // Simple ball physics
  float nx = ballX + ballVX;
  float ny = ballY + ballVY;

  // Wall bounce
  if (nx < 1){ nx = 1; ballVX = -ballVX; }
  if (nx > WIDTH-2){ nx = WIDTH-2; ballVX = -ballVX; }
  if (ny < 1){ ny = 1; ballVY = -ballVY; }
  if (ny > HEIGHT-2){ ny = HEIGHT-2; ballVY = -fabs(ballVY); }

  ballX = nx; ballY = ny;
}

void drawBall(){
  uint32_t c = RGB(255,255,200);
  setXY((uint8_t)roundf(ballX), (uint8_t)roundf(ballY), c);
}

void resetBricks(){
  for (uint8_t r=0; r<BRICK_ROWS; r++)
    for (uint8_t c=0; c<BRICK_COLS; c++)
      bricks[r][c] = true;
  brickSeedHue = (millis()/10) % 65535;
  ballX = WIDTH * 0.5f;
  ballY = HEIGHT - 3;
  ballVX = 0.75f; ballVY = -0.60f;
}