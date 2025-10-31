#include "wifi_manager.h"
#include "config.h"
#include "led_matrix.h"
#include "web_server.h"
#include <WiFi.h>
#include <ArduinoOTA.h>
#include <ESPmDNS.h>

// WiFi status variables
bool wifiConnected = false;
bool otaEnabled = false;
uint32_t lastWifiCheck = 0;

void setupWiFi() {
  Serial.print(F("Connecting to WiFi: "));
  Serial.println(WIFI_SSID);
  
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(F("."));
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    wifiConnected = true;
    Serial.println();
    Serial.print(F("WiFi connected! IP: "));
    Serial.println(WiFi.localIP());
    Serial.print(F("Hostname: "));
    Serial.print(OTA_HOSTNAME);
    Serial.println(F(".local"));
  } else {
    Serial.println(F("\nWiFi connection failed!"));
    wifiConnected = false;
  }
}

void setupOTA() {
  if (!wifiConnected) {
    Serial.println(F("WiFi not connected. Cannot setup OTA."));
    return;
  }
  
  // Set up mDNS
  if (!MDNS.begin(OTA_HOSTNAME)) {
    Serial.println(F("Error setting up mDNS responder!"));
    return;
  }
  
  // Configure OTA
  ArduinoOTA.setHostname(OTA_HOSTNAME);
  ArduinoOTA.setPassword(OTA_PASSWORD);
  
  ArduinoOTA.onStart([]() {
    String type;
    if (ArduinoOTA.getCommand() == U_FLASH) {
      type = "sketch";
    } else { // U_SPIFFS
      type = "filesystem";
    }
    Serial.println("Start updating " + type);
    
    // Turn off LED strip during update
    clearAll();
    strip.show();
  });
  
  ArduinoOTA.onEnd([]() {
    Serial.println(F("\nOTA Update complete!"));
  });
  
  ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
    Serial.printf("Progress: %u%%\\r", (progress / (total / 100)));
    
    // Show progress on LED strip
    clearAll();
    int progressPixels = (progress * WIDTH) / total;
    for (int i = 0; i < progressPixels; i++) {
      setXY(i, HEIGHT/2, RGB(0, 255, 0)); // Green progress bar
    }
    strip.show();
  });
  
  ArduinoOTA.onError([](ota_error_t error) {
    Serial.printf("Error[%u]: ", error);
    if (error == OTA_AUTH_ERROR) {
      Serial.println(F("Auth Failed"));
    } else if (error == OTA_BEGIN_ERROR) {
      Serial.println(F("Begin Failed"));
    } else if (error == OTA_CONNECT_ERROR) {
      Serial.println(F("Connect Failed"));
    } else if (error == OTA_RECEIVE_ERROR) {
      Serial.println(F("Receive Failed"));
    } else if (error == OTA_END_ERROR) {
      Serial.println(F("End Failed"));
    }
    
    // Show error on LED strip
    clearAll();
    for (int i = 0; i < WIDTH; i++) {
      setXY(i, HEIGHT/2, RGB(255, 0, 0)); // Red error bar
    }
    strip.show();
    delay(2000);
  });
  
  ArduinoOTA.begin();
  otaEnabled = true;
  Serial.println(F("OTA ready!"));
  Serial.println(F("Upload via: pio run -t upload --upload-port esp32-lights.local"));
}

void checkWiFiConnection() {
  uint32_t now = millis();
  if (now - lastWifiCheck > WIFI_CHECK_INTERVAL) {
    lastWifiCheck = now;
    
    if (WiFi.status() != WL_CONNECTED && wifiConnected) {
      Serial.println(F("WiFi disconnected! Attempting reconnection..."));
      wifiConnected = false;
      otaEnabled = false;
      if (webServerEnabled) {
        stopWebServer();
      }
      setupWiFi();
      if (wifiConnected) {
        setupOTA();
        setupWebServer();
      }
    }
  }
}