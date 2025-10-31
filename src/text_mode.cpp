#include "text_mode.h"
#include "config.h"
#include "led_matrix.h"
#include "multi_strip.h"
#include "font.h"

// Dynamic text variables
String currentText = "HELLO";
String textSequence[20]; // Support up to 20 words
int sequenceWordCount = 0;
int currentWordIndex = 0;
uint32_t wordDuration = 2000; // 2 seconds per word
uint32_t lastWordChangeTime = 0;
bool sequenceActive = false;

void initTextMode() {
  // Only set up default sequence if no custom sequence is already loaded
  if (sequenceWordCount == 0) {
    // Set up a default word sequence for immediate testing
    String defaultWords[] = {"HI", "YOU", "READY", "TO", "SEE", "THE", "FUTURE", "?"};
    setTextSequence(defaultWords, 8, 2000); // 2 seconds per word
    startTextSequence();
    
    Serial.println("Text mode initialized with default sequence");
  } else {
    // Custom sequence already loaded, just make sure it's running
    if (!sequenceActive) {
      startTextSequence();
    }
    Serial.print("Text mode initialized with custom sequence of ");
    Serial.print(sequenceWordCount);
    Serial.println(" words");
  }
}

void updateTextMode() {
  // Handle text sequence if active
  if (sequenceActive && sequenceWordCount > 0) {
    uint32_t now = millis();
    
    if (now - lastWordChangeTime >= wordDuration) {
      currentWordIndex++;
      
      if (currentWordIndex >= sequenceWordCount) {
        // Sequence finished
        sequenceActive = false;
        currentText = "?"; // End with question mark
        Serial.print("Text sequence completed. Final word: '");
        Serial.print(currentText);
        Serial.println("'");
      } else {
        // Move to next word
        currentText = textSequence[currentWordIndex];
        lastWordChangeTime = now;
        Serial.print("Text changed to word ");
        Serial.print(currentWordIndex);
        Serial.print("/");
        Serial.print(sequenceWordCount);
        Serial.print(": '");
        Serial.print(currentText);
        Serial.println("'");
      }
    }
  }
}

void drawTextMode() {
  #if HARDWARE_TYPE == HARDWARE_CONFIG_DUAL_STRIP
    // Enhanced LED strip text mode: colored base with twinkling effects
    uint32_t baseTime = millis();
    
    // Generate base color from current text content
    uint16_t textHue = 0;
    if (currentText.length() > 0) {
      // Create color based on text content (hash-like approach)
      uint32_t textHash = 0;
      for (int i = 0; i < currentText.length(); i++) {
        textHash = textHash * 31 + currentText.charAt(i);
      }
      textHue = (textHash % 65535); // Convert to 16-bit hue
    }
    
    // Add gentle hue drift over time
    textHue += (uint16_t)(baseTime / 100);
    
    // Simple breathing base for text representation
    uint8_t breathe = (uint8_t)(140 + 80 * sin(baseTime / 1500.0));
    
    // Fill strips with text-based colors (clean and simple)
    for (int i = 0; i < STRIP1_LENGTH; i++) {
      // Simple gradient along strip
      uint16_t pixelHue = textHue + (i * 600);
      uint8_t brightness = constrain(breathe + random(-20, 20), 80, 200);
      
      uint32_t baseColor = multiStrip.HSV16(pixelHue, 200, brightness);
      multiStrip.setStripPixel(1, i, baseColor);
    }
    
    // Second strip with complementary colors (simple)
    if (multiStrip.hasStrip(2)) {
      for (int i = 0; i < STRIP2_LENGTH; i++) {
        // Complementary hue (opposite on color wheel)
        uint16_t pixelHue = textHue + 32768 + (i * 500);
        uint8_t brightness = constrain(breathe + random(-15, 15), 80, 200);
        
        uint32_t baseColor = multiStrip.HSV16(pixelHue, 180, brightness);
        multiStrip.setStripPixel(2, i, baseColor);
      }
    }
    
    // Simple twinkling effect - focused on text representation
    static uint32_t lastTwinkleTime = 0;
    if (baseTime - lastTwinkleTime > 120) { // Gentle twinkle every 120ms
      lastTwinkleTime = baseTime;
      
      // Strip 1 gentle twinkles
      if (random(100) < 25) { // 25% chance for subtle sparkles
        int twinklePos = random(STRIP1_LENGTH);
        uint16_t twinkleHue = textHue + random(-3000, 3000); // Slight hue variation
        uint32_t twinkleColor = multiStrip.HSV16(twinkleHue, 180, 255);
        multiStrip.setStripPixel(1, twinklePos, twinkleColor);
      }
      
      // Strip 2 complementary twinkles
      if (multiStrip.hasStrip(2) && random(100) < 20) { // 20% chance
        int twinklePos = random(STRIP2_LENGTH);
        uint16_t twinkleHue = textHue + 32768 + random(-2000, 2000);
        uint32_t twinkleColor = multiStrip.HSV16(twinkleHue, 160, 255);
        multiStrip.setStripPixel(2, twinklePos, twinkleColor);
      }
    }
    
    // Snow effect - occasional white sparkles for punctuation
    if (currentText.indexOf('?') >= 0 || currentText.indexOf('!') >= 0) {
      static uint32_t lastSnowTime = 0;
      if (baseTime - lastSnowTime > 200) { // Snow every 200ms for punctuation
        lastSnowTime = baseTime;
        
        if (random(100) < 20) { // 20% chance
          int snowPos = random(max(STRIP1_LENGTH, STRIP2_LENGTH));
          uint32_t snowColor = multiStrip.RGB(255, 255, 255);
          
          if (snowPos < STRIP1_LENGTH) {
            multiStrip.setStripPixel(1, snowPos, snowColor);
          }
          if (multiStrip.hasStrip(2) && snowPos < STRIP2_LENGTH) {
            multiStrip.setStripPixel(2, snowPos, snowColor);
          }
        }
      }
    }
    
  #else
    // Original matrix mode - use dynamic text
    if (currentText.length() > 0) {
      uint32_t color = HSV16(43690, 255, 200); // Cyan color
      
      // Calculate text width (5 pixels per char + 1 space between)
      int textWidth = currentText.length() * 6 - 1;
      
      // If text is too wide, start from left edge, otherwise center
      int x = (textWidth > WIDTH) ? 0 : (WIDTH - textWidth) / 2;
      int y = (HEIGHT - 7) / 2;
      
      // Ensure we don't go negative
      if (x < 0) x = 0;
      if (y < 0) y = 0;
      
      drawText5x7(x, y, currentText, color);
    }
  #endif
}

// Dynamic text functions
void setTextSequence(String words[], int wordCount, uint32_t wordDurationMs) {
  if (wordCount > 20) wordCount = 20; // Limit to array size
  
  sequenceWordCount = wordCount;
  wordDuration = wordDurationMs;
  
  Serial.print("Setting text sequence with ");
  Serial.print(wordCount);
  Serial.print(" words: ");
  
  for (int i = 0; i < wordCount; i++) {
    textSequence[i] = words[i];
    Serial.print("'");
    Serial.print(words[i]);
    Serial.print("'");
    if (i < wordCount - 1) Serial.print(", ");
  }
  Serial.println();
  
  currentWordIndex = 0;
  currentText = (wordCount > 0) ? textSequence[0] : "HELLO";
  lastWordChangeTime = millis();
  
  Serial.print("Starting with word: '");
  Serial.print(currentText);
  Serial.println("'");
}

void setCurrentText(String text) {
  currentText = text;
  sequenceActive = false; // Stop any running sequence
}

String getCurrentText() {
  return currentText;
}

void startTextSequence() {
  if (sequenceWordCount > 0) {
    sequenceActive = true;
    currentWordIndex = 0;
    currentText = textSequence[0];
    lastWordChangeTime = millis();
  }
}

void stopTextSequence() {
  sequenceActive = false;
}

bool isTextSequenceRunning() {
  return sequenceActive;
}