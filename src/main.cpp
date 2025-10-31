#include <Arduino.h>
#include <WiFi.h>
#include <ArduinoOTA.h>
#include <ESPmDNS.h>

#include "config.h"
#include "led_matrix.h"
#include "font.h"
#include "display_modes.h"
#include "breakout_mode.h"
#include "wifi_manager.h"
#include "web_server.h"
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

  // Auto mode rotation
  if (autoCycle && (millis() - lastModeSwitchMs >= cycleIntervalMs)) {
    MODE = (MODE % 4) + 1;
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
  strip.show();
}