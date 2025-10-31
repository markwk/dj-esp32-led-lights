#pragma once

#include <Arduino.h>
#include "config.h"

// Motion sensor state management
extern volatile bool motionDetected;
extern volatile unsigned long lastMotionTime;
extern bool motionSensorEnabled;

// Motion sensor functions
void initMotionSensor();
void updateMotionSensor();
bool isMotionDetected();
unsigned long getTimeSinceMotion();
void enableMotionSensor(bool enable);

// Interrupt handler
void IRAM_ATTR motionSensorISR();