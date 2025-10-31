#pragma once
#include <Arduino.h>

// WiFi & OTA functions
void setupWiFi();
void setupOTA();
void checkWiFiConnection();

// WiFi status variables
extern bool wifiConnected;
extern bool otaEnabled;
extern uint32_t lastWifiCheck;