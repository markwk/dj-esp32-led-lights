#include "serial_commands.h"
#include "config.h"
#include "memory_monitor.h"
#include "wifi_manager.h"
#include "display_modes.h"
#include "breakout_mode.h"
#include "rainbow_mode.h"
#include "web_server.h"
#include "led_matrix.h"
#include <WiFi.h>
#include <ArduinoOTA.h>

// Timing variables
#if HARDWARE_TYPE == HARDWARE_CONFIG_QUAD_STRIP
bool autoCycle = false; // Quad strip defaults to continuous rainbow mode
#elif HARDWARE_TYPE == HARDWARE_CONFIG_MATRIX_32x16
bool autoCycle = false; // Matrix board defaults to continuous eye mode
#else
bool autoCycle = true;
#endif
uint32_t cycleIntervalMs = DEFAULT_CYCLE_INTERVAL;
uint32_t lastModeSwitchMs = 0;
uint16_t frameDelayMs = DEFAULT_FRAME_DELAY;

void printHelp(){
  Serial.println(F("\n=== 32x16 Modes Framework ==="));
  Serial.println(F("cycle on|off          : enable/disable auto mode rotate"));
  Serial.println(F("cycle <ms>            : set interval (e.g., 10000 = 10s)"));
  Serial.println(F("m 1            : Rainbow Waves (complex multi-directional flow)"));
  Serial.println(F("m 2            : Arrow Flow (inward pointing animations)"));
  Serial.println(F("m 3            : Text Twinkle (word-based colors + sparkles)"));
  Serial.println(F("m 4            : Breakout Game (interactive brick breaker)"));
  Serial.println(F("m 5            : Eye Gaze (realistic blinking + movement)"));
  Serial.println(F("m 6            : Physics Ball (bouncing with gravity)"));
  Serial.println(F("speed <ms>     : frame delay (e.g., 10..60)"));
  Serial.println(F("b <0..255>     : brightness"));
  Serial.println(F("rot p1 <0|90|180|270>   : rotate LEFT panel"));
  Serial.println(F("rot p2 <0|90|180|270>   : rotate RIGHT panel"));
  Serial.println(F("flip left/top/serp      : flip RIGHT panel mapping"));
  Serial.println(F("reset bricks   : reset brick field (mode 4)"));
  Serial.println(F("rain sat <0-255> | rain val <0-255> | rain speed <0.05-2.0> | rain dir +/-1"));
  Serial.println(F("\n=== WiFi & OTA Commands ==="));
  Serial.println(F("wifi status           : show WiFi connection status"));
  Serial.println(F("wifi connect          : connect to WiFi"));
  Serial.println(F("wifi disconnect       : disconnect from WiFi"));
  Serial.println(F("ota enable            : enable OTA updates"));
  Serial.println(F("ota disable           : disable OTA updates"));
  Serial.println(F("ota status            : show OTA status"));
  Serial.println(F("web enable            : enable web server"));
  Serial.println(F("web disable           : disable web server"));
  Serial.println(F("web status            : show web server status"));
  Serial.println(F("ip                    : show IP address"));
  Serial.println(F("\n=== Memory Monitoring ==="));
  Serial.println(F("mem info              : show detailed memory status"));
  Serial.println(F("mem check             : force memory check"));
  Serial.println(F("h                     : help"));
}

void handleSerial(){
  static String line;
  while (Serial.available()){
    char ch = Serial.read();
    if (ch=='\n' || ch=='\r'){
      if (line.length()){
        if (line=="h") {
          printHelp();
        }
        else if (line=="m 1"){ MODE=1; Serial.println(F("Rainbow Waves: Multi-directional flow")); }
        else if (line=="m 2"){ MODE=2; Serial.println(F("Arrow Flow: Inward animations")); }
        else if (line=="m 3"){ MODE=3; Serial.println(F("Text Twinkle: Word colors + sparkles")); }
        else if (line=="m 4"){ MODE=4; Serial.println(F("Breakout Game: Interactive bricks")); }
        else if (line=="m 5"){ MODE=5; Serial.println(F("Eye Gaze: Realistic movement")); }
        else if (line=="m 6"){ MODE=6; Serial.println(F("Physics Ball: Bouncing simulation")); }
        else if (line.startsWith("speed ")){
          int v = line.substring(6).toInt();
          frameDelayMs = (uint16_t) constrain(v, 5, 120);
          Serial.print(F("frameDelayMs=")); Serial.println(frameDelayMs);
        } else if (line.startsWith("b ")){
          int v = constrain(line.substring(2).toInt(), 0, 255);
          strip.setBrightness((uint8_t)v); strip.show();
          Serial.print(F("brightness=")); Serial.println(v);
        } else if (line.startsWith("rot p1 ")){
          P1_ROT = (uint16_t) line.substring(7).toInt(); 
          Serial.print(F("P1_ROT=")); Serial.println(P1_ROT);
        } else if (line.startsWith("rot p2 ")){
          P2_ROT = (uint16_t) line.substring(7).toInt(); 
          Serial.print(F("P2_ROT=")); Serial.println(P2_ROT);
        } else if (line=="flip left"){ 
          P2_ORIGIN_LEFT ^= 1;  
          Serial.print(F("P2_ORIGIN_LEFT=")); Serial.println(P2_ORIGIN_LEFT); 
        } else if (line=="flip top"){  
          P2_ORIGIN_TOP ^= 1;  
          Serial.print(F("P2_ORIGIN_TOP="));  Serial.println(P2_ORIGIN_TOP); 
        } else if (line=="flip serp"){ 
          P2_SERPENTINE ^= 1; 
          Serial.print(F("P2_SERPENTINE=")); Serial.println(P2_SERPENTINE); 
        } else if (line=="reset bricks"){ 
          resetBricks(); 
          Serial.println(F("Bricks reset")); 
        } else if (line.startsWith("rain sat ")){ 
          rainbowSat = (uint8_t)constrain(line.substring(9).toInt(),0,255); 
        } else if (line.startsWith("rain val ")){ 
          rainbowVal = (uint8_t)constrain(line.substring(9).toInt(),0,255); 
        } else if (line.startsWith("rain speed ")){ 
          rainbowSpeed = constrain(line.substring(11).toFloat(), 0.05f, 2.0f); 
        } else if (line.startsWith("rain dir ")){ 
          rainbowDir = (int8_t)constrain(line.substring(9).toInt(), -1, 1); 
          if (rainbowDir==0) rainbowDir=1; 
        } else if (line=="cycle on"){  
          autoCycle = true;  
          Serial.println(F("autoCycle=ON")); 
        } else if (line=="cycle off"){ 
          autoCycle = false; 
          Serial.println(F("autoCycle=OFF")); 
        } else if (line.startsWith("cycle ")){
          uint32_t v = (uint32_t)line.substring(6).toInt();
          if (v >= 1000 && v <= 600000) { 
            cycleIntervalMs = v; 
            Serial.print(F("cycleIntervalMs=")); Serial.println(cycleIntervalMs); 
          }
        }
        
        // WiFi & OTA commands
        else if (line=="wifi status"){
          Serial.print(F("WiFi: ")); Serial.println(wifiConnected ? F("Connected") : F("Disconnected"));
          if (wifiConnected) {
            Serial.print(F("IP: ")); Serial.println(WiFi.localIP());
            Serial.print(F("RSSI: ")); Serial.print(WiFi.RSSI()); Serial.println(F(" dBm"));
          }
        } else if (line=="wifi connect"){
          setupWiFi();
          if (wifiConnected && !otaEnabled) setupOTA();
        } else if (line=="wifi disconnect"){
          WiFi.disconnect();
          wifiConnected = false;
          otaEnabled = false;
          Serial.println(F("WiFi disconnected"));
        } else if (line=="ota enable"){
          if (wifiConnected) {
            setupOTA();
          } else {
            Serial.println(F("WiFi not connected. Connect first."));
          }
        } else if (line=="ota disable"){
          ArduinoOTA.end();
          otaEnabled = false;
          Serial.println(F("OTA disabled"));
        } else if (line=="ota status"){
          Serial.print(F("OTA: ")); Serial.println(otaEnabled ? F("Enabled") : F("Disabled"));
          if (otaEnabled) {
            Serial.print(F("Hostname: ")); Serial.print(OTA_HOSTNAME); Serial.println(F(".local"));
          }
        } else if (line=="web enable"){
          if (wifiConnected) {
            setupWebServer();
          } else {
            Serial.println(F("WiFi not connected. Connect first."));
          }
        } else if (line=="web disable"){
          stopWebServer();
        } else if (line=="web status"){
          Serial.print(F("Web Server: ")); Serial.println(webServerEnabled ? F("Enabled") : F("Disabled"));
          if (webServerEnabled) {
            Serial.print(F("Access at: http://")); Serial.print(WiFi.localIP()); Serial.println(F("/"));
          }
        } else if (line=="ip"){
          if (wifiConnected) {
            Serial.print(F("IP: ")); Serial.println(WiFi.localIP());
          } else {
            Serial.println(F("WiFi not connected"));
          }
        } else if (line=="mem info"){
          printMemoryInfo();
        } else if (line=="mem check"){
          updateMemoryInfo();
          Serial.println(F("Memory check forced"));
          printMemoryInfo();
        }
        else { 
          Serial.println(F("(unknown) type 'h'")); 
        }
        line = "";
      }
    } else {
      if (line.length() < 64) line += ch;
    }
  }
}