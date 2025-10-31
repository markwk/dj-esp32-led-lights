#include "arrow_mode.h"
#include "config.h"
#include "led_matrix.h"

void initArrowMode() {
  // No specific initialization needed for arrows
}

void updateArrowMode() {
  // Arrow color cycles automatically based on millis()
}

void drawArrowMode() {
  uint32_t arrowColor = HSV16((millis() / 30) % 65535, 255, 200);
  
  // Animation offset - arrows move toward center
  int animOffset = (millis() / 150) % 8; // 0-7 pixel animation cycle
  
  // LEFT ARROW pointing right (>)
  int leftBase = 2 + animOffset; // moves from left toward center
  
  // Arrow shaft (horizontal line)
  for (int x = leftBase; x < leftBase + 5; x++) {
    setXY(x, 8, arrowColor); // middle horizontal line
  }
  
  // Arrow head (triangle pointing right)
  setXY(leftBase + 5, 8, arrowColor);     // tip
  setXY(leftBase + 4, 7, arrowColor);     // upper diagonal
  setXY(leftBase + 4, 9, arrowColor);     // lower diagonal
  setXY(leftBase + 3, 6, arrowColor);     // upper diagonal
  setXY(leftBase + 3, 10, arrowColor);    // lower diagonal
  
  // RIGHT ARROW pointing left (<)
  int rightBase = 29 - animOffset; // moves from right toward center
  
  // Arrow shaft (horizontal line)
  for (int x = rightBase; x > rightBase - 5; x--) {
    setXY(x, 8, arrowColor); // middle horizontal line
  }
  
  // Arrow head (triangle pointing left)
  setXY(rightBase - 5, 8, arrowColor);    // tip
  setXY(rightBase - 4, 7, arrowColor);    // upper diagonal
  setXY(rightBase - 4, 9, arrowColor);    // lower diagonal
  setXY(rightBase - 3, 6, arrowColor);    // upper diagonal
  setXY(rightBase - 3, 10, arrowColor);   // lower diagonal
}