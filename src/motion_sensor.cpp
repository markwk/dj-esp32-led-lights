#include "motion_sensor.h"

// Motion sensor state variables
volatile bool motionDetected = false;
volatile unsigned long lastMotionTime = 0;
bool motionSensorEnabled = false;

void initMotionSensor() {
#if HAS_MOTION_SENSOR
    pinMode(MOTION_SENSOR_PIN, INPUT);
    attachInterrupt(digitalPinToInterrupt(MOTION_SENSOR_PIN), motionSensorISR, RISING);
    motionSensorEnabled = true;
    Serial.print(F("Motion sensor initialized on pin "));
    Serial.println(MOTION_SENSOR_PIN);
#else
    motionSensorEnabled = false;
    Serial.println(F("Motion sensor disabled (not configured for this hardware)"));
#endif
}

void IRAM_ATTR motionSensorISR() {
    motionDetected = true;
    lastMotionTime = millis();
}

void updateMotionSensor() {
    if (!motionSensorEnabled) return;
    
    // Reset motion detected flag after processing
    // (The interrupt sets it to true, modes can read it, then it gets reset)
    static unsigned long lastResetTime = 0;
    unsigned long now = millis();
    
    // Reset motion flag after 100ms to ensure modes have time to read it
    if (motionDetected && (now - lastMotionTime > 100)) {
        motionDetected = false;
    }
}

bool isMotionDetected() {
    return motionDetected;
}

unsigned long getTimeSinceMotion() {
    if (!motionSensorEnabled || lastMotionTime == 0) {
        return ULONG_MAX; // No motion detected yet
    }
    return millis() - lastMotionTime;
}

void enableMotionSensor(bool enable) {
#if HAS_MOTION_SENSOR
    if (enable && !motionSensorEnabled) {
        initMotionSensor();
    } else if (!enable && motionSensorEnabled) {
        detachInterrupt(digitalPinToInterrupt(MOTION_SENSOR_PIN));
        motionSensorEnabled = false;
        motionDetected = false;
        Serial.println(F("Motion sensor disabled"));
    }
#endif
}