#pragma once
#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include "config.h"

// Forward declaration for mode context
struct ModeContext;

class MultiStripController {
private:
    Adafruit_NeoPixel* strip1;
    Adafruit_NeoPixel* strip2;
    Adafruit_NeoPixel* strip3;
    Adafruit_NeoPixel* strip4;
    bool hasSecondStrip;
    bool hasThirdStrip;
    bool hasFourthStrip;
    bool isMatrixMode;
    uint16_t strip1Length;
    uint16_t strip2Length;
    uint16_t strip3Length;
    uint16_t strip4Length;
    
    // Matrix mapping functions (from original led_matrix.cpp)
    void rotLocal(uint8_t &x, uint8_t &y, uint16_t rotDeg);
    uint16_t mapInPanel(uint8_t x, uint8_t y, uint8_t serp, uint8_t top, uint8_t left);
    uint16_t XY(uint8_t gx, uint8_t gy);
    
public:
    MultiStripController();
    ~MultiStripController();
    
    // Initialization
    void init();
    
    // Basic strip control
    void setStripPixel(uint8_t stripIndex, uint16_t pixelIndex, uint32_t color);
    void setAllPixels(uint32_t color);
    void clearAll();
    void showAll();
    void setBrightness(uint8_t brightness);
    uint8_t getBrightness();
    
    // Matrix mode functions (backward compatibility)
    void setXY(uint8_t x, uint8_t y, uint32_t color);
    
    // Color utility functions
    uint32_t RGB(uint8_t r, uint8_t g, uint8_t b);
    uint32_t HSV16(uint16_t h, uint8_t s = 255, uint8_t v = 255);
    
    // Strip information
    uint16_t getStripLength(uint8_t stripIndex);
    bool hasStrip(uint8_t stripIndex);
    bool getIsMatrixMode() { return isMatrixMode; }
    
    // Hardware configuration info
    String getHardwareType();
    void getHardwareInfo(String& info);
};

// Mode context structure for enhanced modes
struct ModeContext {
    MultiStripController* strips;
    bool motionDetected;
    uint32_t timeSinceMotion;
    bool debugMode;
    uint32_t frameTime;
    bool isMatrixMode;
};

// Global multi-strip controller instance
extern MultiStripController multiStrip;