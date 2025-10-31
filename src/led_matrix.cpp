#include "led_matrix.h"
#include "multi_strip.h"
#include "config.h"

// Global matrix object (for backward compatibility)
Adafruit_NeoPixel strip(NUM_LEDS, PIN_DATA, NEO_GRB + NEO_KHZ800);

// Panel configuration variables
uint8_t P2_SERPENTINE = 1;
uint8_t P2_ORIGIN_TOP = 1;
uint8_t P2_ORIGIN_LEFT = 1;
uint16_t P1_ROT = 90;
uint16_t P2_ROT = 90;

void initMatrix() {
  strip.begin();
  strip.setBrightness(DEFAULT_BRIGHTNESS);
  clearAll();
  strip.show();
}

void rotLocal(uint8_t &x, uint8_t &y, uint16_t rotDeg){
  uint8_t ox = x, oy = y;
  switch(rotDeg % 360){
    case 0:   break;
    case 90:  x = (uint8_t)(PANEL_H - 1 - oy); y = ox; break;
    case 180: x = (uint8_t)(PANEL_W - 1 - ox); y = (uint8_t)(PANEL_H - 1 - oy); break;
    case 270: x = oy; y = (uint8_t)(PANEL_W - 1 - ox); break;
  }
}

uint16_t mapInPanel(uint8_t x, uint8_t y, uint8_t serp, uint8_t top, uint8_t left) {
  if (!left)  x = (PANEL_W - 1) - x;
  if (!top)   y = (PANEL_H - 1) - y;
  if (serp) return (y & 1) ? (y * PANEL_W + (PANEL_W - 1 - x))
                           : (y * PANEL_W + x);
  return y * PANEL_W + x;
}

uint16_t XY(uint8_t gx, uint8_t gy) {
  if (gx >= WIDTH)  gx = WIDTH-1;
  if (gy >= HEIGHT) gy = HEIGHT-1;

  uint8_t panelX = gx / PANEL_W;
  uint8_t lx     = gx % PANEL_W;
  uint8_t ly     = gy % PANEL_H;
  uint16_t base  = panelX * (PANEL_W * PANEL_H);

  if (panelX == 0){
    rotLocal(lx, ly, P1_ROT);
    return base + mapInPanel(lx, ly, P1_SERPENTINE, P1_ORIGIN_TOP, P1_ORIGIN_LEFT);
  } else {
    rotLocal(lx, ly, P2_ROT);
    return base + mapInPanel(lx, ly, P2_SERPENTINE, P2_ORIGIN_TOP, P2_ORIGIN_LEFT);
  }
}

void setXY(uint8_t x, uint8_t y, uint32_t c){ 
  // Use multi-strip controller if available, otherwise fallback to original
  if (multiStrip.getIsMatrixMode()) {
    multiStrip.setXY(x, y, c);
  } else {
    strip.setPixelColor(XY(x,y), c); 
  }
}

uint32_t RGB(uint8_t r,uint8_t g,uint8_t b){ 
  // Prefer multi-strip controller for color functions
  return multiStrip.RGB(r, g, b);
}

uint32_t HSV16(uint16_t h, uint8_t s, uint8_t v){
  // Prefer multi-strip controller for color functions
  return multiStrip.HSV16(h, s, v);
}

void clearAll(){ 
  // Use multi-strip controller to clear all strips
  multiStrip.clearAll();
}