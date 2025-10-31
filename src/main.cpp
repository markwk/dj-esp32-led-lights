#include <Arduino.h>
#include <WiFi.h>
#include <ArduinoOTA.h>
#include <ESPmDNS.h>

#include "config.h"
#include "memory_monitor.h"
#include "led_matrix.h"
#include "multi_strip.h"
#include "motion_sensor.h"
#include "font.h"
#include "display_modes.h"
#include "breakout_mode.h"
#include "wifi_manager.h"
#include "web_server.h"
#include "serial_commands.h"

// Rainbow test function for dual-strip mode (based on working example)
void testDualStrips() {
  static uint32_t lastUpdate = 0;
  static uint32_t hueBase = 0;
  static uint8_t waveOffset = 0;
  
  uint32_t now = millis();
  if (now - lastUpdate < 25) return; // Update every 25ms for smooth animation
  lastUpdate = now;
  
  // Clear all strips
  multiStrip.clearAll();
  
  // Create rainbow wave effect (based on HSV16 from reference code)
  for (uint16_t i = 0; i < max(STRIP1_LENGTH, STRIP2_LENGTH); i++) {
    // Calculate hue based on position and time for wave effect
    uint16_t hue = hueBase + (i * 1500) + (waveOffset * 300);
    uint32_t color = multiStrip.HSV16(hue, 255, 200);  // Full saturation, medium brightness
    
    // Set pixel on both strips (try both indexing methods)
    if (i < STRIP1_LENGTH) {
      multiStrip.setStripPixel(0, i, color);  // Strip 1 (0-based)
      multiStrip.setStripPixel(1, i, color);  // Strip 1 (1-based)
    }
    if (i < STRIP2_LENGTH) {
      multiStrip.setStripPixel(2, i, color);  // Strip 2
    }
  }
  
  // Show the changes
  multiStrip.showAll();
  
  // Advance the rainbow animation
  hueBase += 200;  // Slow color cycle like in reference code
  waveOffset++;
  
  // Debug output every 2 seconds
  static uint32_t lastDebug = 0;
  if (now - lastDebug > 2000) {
    lastDebug = now;
    Serial.print(F("Rainbow test - Strip1: "));
    Serial.print(multiStrip.hasStrip(1) ? "OK" : "MISSING");
    Serial.print(F(", Strip2: "));
    Serial.println(multiStrip.hasStrip(2) ? "OK" : "MISSING");
  }
}

void setup(){
  Serial.begin(115200);
  delay(30);
  
  // Print hardware configuration
  Serial.println(F("\n=== Hardware Configuration ==="));
  Serial.print(F("Hardware Type: "));
  Serial.println(HARDWARE_TYPE);
  Serial.print(F("Strip 1 Pin: "));
  Serial.print(STRIP1_PIN);
  Serial.print(F(", Length: "));
  Serial.println(STRIP1_LENGTH);
  #if STRIP2_ENABLED
  Serial.print(F("Strip 2 Pin: "));
  Serial.print(STRIP2_PIN);
  Serial.print(F(", Length: "));
  Serial.println(STRIP2_LENGTH);
  #endif
  #if HAS_MOTION_SENSOR
  Serial.print(F("Motion Sensor Pin: "));
  Serial.println(MOTION_SENSOR_PIN);
  #endif
  
  // Initialize memory monitoring first
  initMemoryMonitor();
  
  // Initialize LED matrix/strips
  initMatrix();  // Keep for backward compatibility
  multiStrip.init();  // New multi-strip controller
  
  // Initialize motion sensor
  initMotionSensor();
  
  // Initialize WiFi and OTA
  Serial.println(F("\n=== WiFi & OTA Setup ==="));
  Serial.print(F("SSID: ")); Serial.println(WIFI_SSID);
  
  setupWiFi();
  if (wifiConnected) {
    setupOTA();
    setupWebServer();
  }

  // Initialize game state
  resetBricks();
  lastModeSwitchMs = millis();

  printHelp();
  Serial.println(F("Tip: confirm panel orientation with 'rot p1 ...' and 'rot p2 ...'"));
}

void loop(){
  // Handle OTA updates
  if (otaEnabled) {
    ArduinoOTA.handle();
  }
  
  // Check WiFi connection periodically
  checkWiFiConnection();
  
  // Handle web server (automatic with AsyncWebServer)
  handleWebServer();
  
  // Handle serial commands
  handleSerial();
  
  // Update memory monitoring
  updateMemoryInfo();
  
  // Update motion sensor
  updateMotionSensor();

  // Auto mode rotation
  if (autoCycle && (millis() - lastModeSwitchMs >= cycleIntervalMs)) {
    MODE = (MODE % 6) + 1;
    lastModeSwitchMs = millis();
  }

  // Frame timing
  static uint32_t lastMs = 0;
  uint32_t now = millis();
  if (now - lastMs < frameDelayMs) return;
  lastMs = now;

  // Clear and run current mode using new orchestration
  clearAll();
  runCurrentMode();
  
  // Show on appropriate hardware
  #if HARDWARE_TYPE == HARDWARE_CONFIG_DUAL_STRIP
    multiStrip.showAll();
  #else
    multiStrip.showAll();  // Use multiStrip for matrix mode too
    // strip.show();  // Legacy strip - kept as backup
  #endif
}