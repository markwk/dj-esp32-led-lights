#include "arrow_mode.h"
#include "config.h"
#include "led_matrix.h"
#include "multi_strip.h"

void initArrowMode() {
  // No specific initialization needed for arrows
}

void updateArrowMode() {
  // Arrow color cycles automatically based on millis()
}

void drawArrowMode() {
  #if HARDWARE_TYPE == HARDWARE_CONFIG_DUAL_STRIP
    // Dual strip mode: synchronized arrows moving toward center
    uint32_t arrowColor1 = multiStrip.HSV16((millis() / 20) % 65535, 255, 220);
    uint32_t arrowColor2 = multiStrip.HSV16(((millis() / 20) + 21845) % 65535, 255, 220); // Different hue
    
    int animOffset = (millis() / 100) % (STRIP1_LENGTH / 2); // Animation cycle
    
    // Strip 1: Arrow moving from both ends toward center
    for (int i = 0; i < 8; i++) {
      int leftPos = animOffset + i;
      int rightPos = STRIP1_LENGTH - 1 - animOffset - i;
      
      if (leftPos < STRIP1_LENGTH / 2) {
        uint8_t brightness = 255 - (i * 25); // Fade tail
        uint32_t color = multiStrip.HSV16((millis() / 20) % 65535, 255, brightness);
        multiStrip.setStripPixel(1, leftPos, color);
      }
      if (rightPos >= STRIP1_LENGTH / 2) {
        uint8_t brightness = 255 - (i * 25);
        uint32_t color = multiStrip.HSV16((millis() / 20) % 65535, 255, brightness);
        multiStrip.setStripPixel(1, rightPos, color);
      }
    }
    
    // Strip 2: Different pattern with complementary colors
    for (int i = 0; i < 10; i++) {
      int leftPos = animOffset + i;
      int rightPos = STRIP2_LENGTH - 1 - animOffset - i;
      
      if (leftPos < STRIP2_LENGTH / 2) {
        uint8_t brightness = 255 - (i * 20);
        uint32_t color = multiStrip.HSV16(((millis() / 20) + 32768) % 65535, 255, brightness);
        multiStrip.setStripPixel(2, leftPos, color);
      }
      if (rightPos >= STRIP2_LENGTH / 2) {
        uint8_t brightness = 255 - (i * 20);
        uint32_t color = multiStrip.HSV16(((millis() / 20) + 32768) % 65535, 255, brightness);
        multiStrip.setStripPixel(2, rightPos, color);
      }
    }
    
  #else
    // Original matrix mode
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
  #endif
}