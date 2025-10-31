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