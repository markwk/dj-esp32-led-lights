#include "rainbow_mode.h"
#include "config.h"
#include "led_matrix.h"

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
  for (uint8_t y = 0; y < HEIGHT; y++) {
    for (uint8_t x = 0; x < WIDTH; x++) {
      uint16_t h = (rainbowBaseHue + (x * 350) + (y * 180)) % 65535;
      setXY(x, y, HSV16(h, rainbowSat, rainbowVal));
    }
  }
}