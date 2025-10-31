#pragma once
#include <Arduino.h>

// Web server status
extern bool webServerEnabled;

// Web server functions
void setupWebServer();
void handleWebServer();
void stopWebServer();