#pragma once
#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

// LED matrix functions
void initMatrix();
uint16_t XY(uint8_t gx, uint8_t gy);
void setXY(uint8_t x, uint8_t y, uint32_t c);
uint32_t RGB(uint8_t r, uint8_t g, uint8_t b);
uint32_t HSV16(uint16_t h, uint8_t s = 255, uint8_t v = 255);
void clearAll();

// Panel mapping functions
void rotLocal(uint8_t &x, uint8_t &y, uint16_t rotDeg);
uint16_t mapInPanel(uint8_t x, uint8_t y, uint8_t serp, uint8_t top, uint8_t left);

// Global matrix object
extern Adafruit_NeoPixel strip;

// Panel configuration variables
extern uint8_t P2_SERPENTINE;
extern uint8_t P2_ORIGIN_TOP;
extern uint8_t P2_ORIGIN_LEFT;
extern uint16_t P1_ROT;
extern uint16_t P2_ROT;