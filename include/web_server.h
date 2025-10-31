#pragma once
#include <Arduino.h>

// Web server status
extern bool webServerEnabled;

// New web interface controls
extern bool loopingMode;
extern uint16_t animationBPM;

// Web server functions
void setupWebServer();
void handleWebServer();
void stopWebServer();