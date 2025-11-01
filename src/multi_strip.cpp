#include "multi_strip.h"
#include "config.h"

// Global multi-strip controller instance
MultiStripController multiStrip;

// External variables from original led_matrix.cpp
extern uint8_t P2_SERPENTINE;
extern uint8_t P2_ORIGIN_TOP;
extern uint8_t P2_ORIGIN_LEFT;
extern uint16_t P1_ROT;
extern uint16_t P2_ROT;

MultiStripController::MultiStripController() 
    : strip1(nullptr), strip2(nullptr), strip3(nullptr), strip4(nullptr),
      hasSecondStrip(STRIP2_ENABLED), 
      #ifdef STRIP3_ENABLED
      hasThirdStrip(STRIP3_ENABLED),
      #else
      hasThirdStrip(false),
      #endif
      #ifdef STRIP4_ENABLED
      hasFourthStrip(STRIP4_ENABLED),
      #else
      hasFourthStrip(false),
      #endif
      isMatrixMode(IS_MATRIX_MODE), 
      strip1Length(STRIP1_LENGTH), 
      strip2Length(STRIP2_LENGTH),
      #ifdef STRIP3_LENGTH
      strip3Length(STRIP3_LENGTH),
      #else
      strip3Length(0),
      #endif
      #ifdef STRIP4_LENGTH
      strip4Length(STRIP4_LENGTH)
      #else
      strip4Length(0)
      #endif
      {
}

MultiStripController::~MultiStripController() {
    if (strip1) delete strip1;
    if (strip2) delete strip2;
    if (strip3) delete strip3;
    if (strip4) delete strip4;
}

void MultiStripController::init() {
    // Initialize Strip 1 (always present)
    strip1 = new Adafruit_NeoPixel(strip1Length, STRIP1_PIN, NEO_GRB + NEO_KHZ800);
    strip1->begin();
    strip1->setBrightness(DEFAULT_BRIGHTNESS);
    
    // Initialize Strip 2 if enabled
    if (hasSecondStrip && strip2Length > 0) {
        strip2 = new Adafruit_NeoPixel(strip2Length, STRIP2_PIN, NEO_GRB + NEO_KHZ800);
        strip2->begin();
        strip2->setBrightness(DEFAULT_BRIGHTNESS);
    }
    
    // Initialize Strip 3 if enabled
    #ifdef STRIP3_PIN
    if (hasThirdStrip && strip3Length > 0) {
        strip3 = new Adafruit_NeoPixel(strip3Length, STRIP3_PIN, NEO_GRB + NEO_KHZ800);
        strip3->begin();
        strip3->setBrightness(DEFAULT_BRIGHTNESS);
    }
    #endif
    
    // Initialize Strip 4 if enabled
    #ifdef STRIP4_PIN
    if (hasFourthStrip && strip4Length > 0) {
        strip4 = new Adafruit_NeoPixel(strip4Length, STRIP4_PIN, NEO_GRB + NEO_KHZ800);
        strip4->begin();
        strip4->setBrightness(DEFAULT_BRIGHTNESS);
    }
    #endif
    
    clearAll();
    showAll();
    
    Serial.print(F("MultiStrip initialized: "));
    Serial.print(getHardwareType());
    Serial.print(F(", Strip1: ")); Serial.print(strip1Length);
    if (hasSecondStrip) {
        Serial.print(F(" LEDs, Strip2: ")); Serial.print(strip2Length);
    }
    if (hasThirdStrip) {
        Serial.print(F(" LEDs, Strip3: ")); Serial.print(strip3Length);
    }
    if (hasFourthStrip) {
        Serial.print(F(" LEDs, Strip4: ")); Serial.print(strip4Length);
    }
    Serial.println(F(" LEDs"));
}

void MultiStripController::setStripPixel(uint8_t stripIndex, uint16_t pixelIndex, uint32_t color) {
    if (stripIndex == 1 || stripIndex == 0) {  // Strip 1 (support both 0 and 1 indexing)
        if (strip1 && pixelIndex < strip1Length) {
            strip1->setPixelColor(pixelIndex, color);
        }
    } else if (stripIndex == 2) {  // Strip 2
        if (strip2 && hasSecondStrip && pixelIndex < strip2Length) {
            strip2->setPixelColor(pixelIndex, color);
        }
    } else if (stripIndex == 3) {  // Strip 3
        if (strip3 && hasThirdStrip && pixelIndex < strip3Length) {
            strip3->setPixelColor(pixelIndex, color);
        }
    } else if (stripIndex == 4) {  // Strip 4
        if (strip4 && hasFourthStrip && pixelIndex < strip4Length) {
            strip4->setPixelColor(pixelIndex, color);
        }
    }
}

void MultiStripController::setAllPixels(uint32_t color) {
    if (strip1) {
        for (uint16_t i = 0; i < strip1Length; i++) {
            strip1->setPixelColor(i, color);
        }
    }
    if (strip2 && hasSecondStrip) {
        for (uint16_t i = 0; i < strip2Length; i++) {
            strip2->setPixelColor(i, color);
        }
    }
    if (strip3 && hasThirdStrip) {
        for (uint16_t i = 0; i < strip3Length; i++) {
            strip3->setPixelColor(i, color);
        }
    }
    if (strip4 && hasFourthStrip) {
        for (uint16_t i = 0; i < strip4Length; i++) {
            strip4->setPixelColor(i, color);
        }
    }
}

void MultiStripController::clearAll() {
    setAllPixels(0);
}

void MultiStripController::showAll() {
    if (strip1) strip1->show();
    if (strip2 && hasSecondStrip) strip2->show();
    if (strip3 && hasThirdStrip) strip3->show();
    if (strip4 && hasFourthStrip) strip4->show();
}

void MultiStripController::setBrightness(uint8_t brightness) {
    if (strip1) strip1->setBrightness(brightness);
    if (strip2 && hasSecondStrip) strip2->setBrightness(brightness);
    if (strip3 && hasThirdStrip) strip3->setBrightness(brightness);
    if (strip4 && hasFourthStrip) strip4->setBrightness(brightness);
}

uint8_t MultiStripController::getBrightness() {
    return strip1 ? strip1->getBrightness() : 0;
}

// Matrix mode XY mapping (from original led_matrix.cpp)
void MultiStripController::setXY(uint8_t x, uint8_t y, uint32_t color) {
    if (isMatrixMode && strip1) {
        uint16_t index = XY(x, y);
        strip1->setPixelColor(index, color);
    }
}

void MultiStripController::rotLocal(uint8_t &x, uint8_t &y, uint16_t rotDeg) {
    uint8_t ox = x, oy = y;
    switch(rotDeg % 360) {
        case 0:   break;
        case 90:  x = (uint8_t)(PANEL_H - 1 - oy); y = ox; break;
        case 180: x = (uint8_t)(PANEL_W - 1 - ox); y = (uint8_t)(PANEL_H - 1 - oy); break;
        case 270: x = oy; y = (uint8_t)(PANEL_W - 1 - ox); break;
    }
}

uint16_t MultiStripController::mapInPanel(uint8_t x, uint8_t y, uint8_t serp, uint8_t top, uint8_t left) {
    if (!left)  x = (PANEL_W - 1) - x;
    if (!top)   y = (PANEL_H - 1) - y;
    if (serp) return (y & 1) ? (y * PANEL_W + (PANEL_W - 1 - x))
                             : (y * PANEL_W + x);
    return y * PANEL_W + x;
}

uint16_t MultiStripController::XY(uint8_t gx, uint8_t gy) {
    if (!isMatrixMode) return gx; // Linear addressing for strips
    
    if (gx >= WIDTH)  gx = WIDTH-1;
    if (gy >= HEIGHT) gy = HEIGHT-1;

    uint8_t panelX = gx / PANEL_W;
    uint8_t lx     = gx % PANEL_W;
    uint8_t ly     = gy % PANEL_H;
    uint16_t base  = panelX * (PANEL_W * PANEL_H);

    if (panelX == 0) {
        rotLocal(lx, ly, P1_ROT);
        return base + mapInPanel(lx, ly, P1_SERPENTINE, P1_ORIGIN_TOP, P1_ORIGIN_LEFT);
    } else {
        rotLocal(lx, ly, P2_ROT);
        return base + mapInPanel(lx, ly, P2_SERPENTINE, P2_ORIGIN_TOP, P2_ORIGIN_LEFT);
    }
}

uint32_t MultiStripController::RGB(uint8_t r, uint8_t g, uint8_t b) {
    return strip1 ? strip1->Color(r, g, b) : 0;
}

uint32_t MultiStripController::HSV16(uint16_t h, uint8_t s, uint8_t v) {
    return strip1 ? strip1->gamma32(strip1->ColorHSV(h, s, v)) : 0;
}

uint16_t MultiStripController::getStripLength(uint8_t stripIndex) {
    if (stripIndex == 1 || stripIndex == 0) return strip1Length;
    if (stripIndex == 2) return hasSecondStrip ? strip2Length : 0;
    if (stripIndex == 3) return hasThirdStrip ? strip3Length : 0;
    if (stripIndex == 4) return hasFourthStrip ? strip4Length : 0;
    return 0;
}

bool MultiStripController::hasStrip(uint8_t stripIndex) {
    if (stripIndex == 1 || stripIndex == 0) return strip1 != nullptr;
    if (stripIndex == 2) return hasSecondStrip && strip2 != nullptr;
    if (stripIndex == 3) return hasThirdStrip && strip3 != nullptr;
    if (stripIndex == 4) return hasFourthStrip && strip4 != nullptr;
    return false;
}

String MultiStripController::getHardwareType() {
    #if HARDWARE_TYPE == HARDWARE_CONFIG_MATRIX_32x16
        return "🔲 LED Matrix 32x16";
    #elif HARDWARE_TYPE == HARDWARE_CONFIG_DUAL_STRIP
        return "💡 Dual LED Strips + Motion";
    #elif HARDWARE_TYPE == HARDWARE_CONFIG_QUAD_STRIP
        return "💡💡💡💡 Quad LED Strips";
    #elif HARDWARE_TYPE == HARDWARE_CONFIG_MIXED
        return "🔲💡 Matrix + Strip + Motion";
    #else
        return "❓ Unknown Hardware";
    #endif
}

void MultiStripController::getHardwareInfo(String& info) {
    info = "Hardware: " + getHardwareType();
    info += ", Strip1: " + String(strip1Length) + " LEDs (GPIO " + String(STRIP1_PIN) + ")";
    if (hasSecondStrip) {
        info += ", Strip2: " + String(strip2Length) + " LEDs (GPIO " + String(STRIP2_PIN) + ")";
    }
    #ifdef STRIP3_PIN
    if (hasThirdStrip) {
        info += ", Strip3: " + String(strip3Length) + " LEDs (GPIO " + String(STRIP3_PIN) + ")";
    }
    #endif
    #ifdef STRIP4_PIN
    if (hasFourthStrip) {
        info += ", Strip4: " + String(strip4Length) + " LEDs (GPIO " + String(STRIP4_PIN) + ")";
    }
    #endif
    #if HAS_MOTION_SENSOR
        info += ", Motion Sensor: GPIO " + String(MOTION_SENSOR_PIN);
    #endif
}