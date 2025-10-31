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