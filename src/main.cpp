#include <Arduino.h>
#include <WiFi.h>
#include <ArduinoOTA.h>
#include <ESPmDNS.h>

#include "config.h"
#include "led_matrix.h"
#include "font.h"
#include "display_modes.h"
#include "wifi_manager.h"
#include "serial_commands.h"

void setup(){
  Serial.begin(115200);
  delay(30);
  
  // Initialize LED matrix
  initMatrix();
  
  // Initialize WiFi and OTA
  Serial.println(F("\n=== WiFi & OTA Setup ==="));
  Serial.print(F("SSID: ")); Serial.println(WIFI_SSID);
  
  setupWiFi();
  if (wifiConnected) {
    setupOTA();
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
  
  // Handle serial commands
  handleSerial();

  // Auto mode rotation
  if (autoCycle && (millis() - lastModeSwitchMs >= cycleIntervalMs)) {
    MODE = (MODE % 4) + 1;
    lastModeSwitchMs = millis();
  }

  // Reset bricks when entering brick mode
  if (MODE != lastMODE) {
    if (MODE == 4) {
      resetBricks();
    }
    lastMODE = MODE;
  }

  // Frame timing
  static uint32_t lastMs = 0;
  uint32_t now = millis();
  if (now - lastMs < frameDelayMs) return;
  lastMs = now;

  // Clear and draw current mode
  clearAll();

  switch(MODE) {
    case 1:
      drawRainbow();
      break;
    case 2:
      drawInwardArrows();
      break;
    case 3:
      drawText();
      break;
    case 4:
      drawBricks();
      updateBall();
      drawBall();
      break;
  }

  strip.show();
}