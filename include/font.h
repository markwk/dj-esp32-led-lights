#pragma once
#include <Arduino.h>
#include <pgmspace.h>

// Font functions
int fontIndex(char ch);
int drawChar5x7(int x, int y, char ch, uint32_t color);
int drawText5x7(int ox, int oy, const String& s, uint32_t color, int count = -1);

// 5x7 Font data
extern const uint8_t FONT5x7[][5] PROGMEM;