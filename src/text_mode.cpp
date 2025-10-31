#include "text_mode.h"
#include "config.h"
#include "led_matrix.h"
#include "font.h"

void initTextMode() {
  // No specific initialization needed for text display
}

void updateTextMode() {
  // Static text display - no updates needed
}

void drawTextMode() {
  String text = "HELLO";
  uint32_t color = HSV16(43690, 255, 200); // Cyan color
  
  int textWidth = text.length() * 6 - 1; // 5*6-1 = 29 pixels
  int x = (WIDTH - textWidth) / 2;       // (32-29)/2 = 1.5 -> 1
  int y = (HEIGHT - 7) / 2;              // (16-7)/2 = 4.5 -> 4
  
  drawText5x7(x, y, text, color);
}