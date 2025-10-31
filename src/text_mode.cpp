#include "text_mode.h"
#include "config.h"
#include "led_matrix.h"
#include "multi_strip.h"
#include "font.h"

void initTextMode() {
  // No specific initialization needed for text display
}

void updateTextMode() {
  // Static text display - no updates needed
}

void drawTextMode() {
  #if HARDWARE_TYPE == HARDWARE_CONFIG_DUAL_STRIP
    // Dual strip mode: white vibing with sparks
    uint32_t baseTime = millis();
    
    // White vibing base - breathing effect
    uint8_t breathe = (uint8_t)(128 + 127 * sin((baseTime / 800.0) * 2 * PI));
    uint32_t whiteBase = multiStrip.RGB(breathe, breathe, breathe);
    
    // Fill both strips with breathing white
    for (int i = 0; i < STRIP1_LENGTH; i++) {
      // Add subtle pulsing variation along strip
      uint8_t variation = (uint8_t)(20 * sin((i / 10.0) + (baseTime / 600.0)));
      uint8_t finalBrightness = constrain(breathe + variation, 20, 255);
      uint32_t color = multiStrip.RGB(finalBrightness, finalBrightness, finalBrightness);
      multiStrip.setStripPixel(1, i, color);
    }
    
    for (int i = 0; i < STRIP2_LENGTH; i++) {
      uint8_t variation = (uint8_t)(25 * sin((i / 8.0) + (baseTime / 500.0)));
      uint8_t finalBrightness = constrain(breathe + variation, 20, 255);
      uint32_t color = multiStrip.RGB(finalBrightness, finalBrightness, finalBrightness);
      multiStrip.setStripPixel(2, i, color);
    }
    
    // Random sparks - bright white flashes
    static uint32_t lastSparkTime = 0;
    if (baseTime - lastSparkTime > 150) { // New spark every 150ms
      lastSparkTime = baseTime;
      
      // Strip 1 sparks
      if (random(100) < 30) { // 30% chance
        int sparkPos = random(STRIP1_LENGTH);
        multiStrip.setStripPixel(1, sparkPos, multiStrip.RGB(255, 255, 255));
      }
      
      // Strip 2 sparks  
      if (random(100) < 25) { // 25% chance
        int sparkPos = random(STRIP2_LENGTH);
        multiStrip.setStripPixel(2, sparkPos, multiStrip.RGB(255, 255, 255));
      }
    }
    
  #else
    // Original matrix mode
    String text = "HELLO";
    uint32_t color = HSV16(43690, 255, 200); // Cyan color
    
    int textWidth = text.length() * 6 - 1; // 5*6-1 = 29 pixels
    int x = (WIDTH - textWidth) / 2;       // (32-29)/2 = 1.5 -> 1
    int y = (HEIGHT - 7) / 2;              // (16-7)/2 = 4.5 -> 4
    
    drawText5x7(x, y, text, color);
  #endif
}