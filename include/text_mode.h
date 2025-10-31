#pragma once
#include <Arduino.h>

// Text mode functions
void initTextMode();
void updateTextMode();
void drawTextMode();

// Dynamic text functions
void setTextSequence(String words[], int wordCount, uint32_t wordDurationMs = 2000);
void setCurrentText(String text);
String getCurrentText();
void startTextSequence();
void stopTextSequence();
bool isTextSequenceRunning();