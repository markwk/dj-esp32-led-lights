#pragma once

// Hardware Configuration Types
#define HARDWARE_CONFIG_MATRIX_32x16    1
#define HARDWARE_CONFIG_DUAL_STRIP      2
#define HARDWARE_CONFIG_QUAD_STRIP      3
#define HARDWARE_CONFIG_MIXED           4

// Set your hardware type (change this for different boards)
#ifndef HARDWARE_TYPE
#define HARDWARE_TYPE HARDWARE_CONFIG_MATRIX_32x16
#endif

// Hardware-specific configurations
#if HARDWARE_TYPE == HARDWARE_CONFIG_MATRIX_32x16
    // Original 32x16 LED Matrix Configuration
    #define STRIP1_PIN 14
    #define STRIP1_LENGTH 512           // 32x16 = 512 LEDs
    #define STRIP2_PIN 13               // Not used but defined
    #define STRIP2_LENGTH 0             // No second strip
    #define STRIP2_ENABLED false
    #define HAS_MOTION_SENSOR false
    #define MOTION_SENSOR_PIN 27        // Defined but not used
    #define IS_MATRIX_MODE true
    
    // Matrix-specific definitions (for backward compatibility)
    #define PIN_DATA STRIP1_PIN
    #define PANEL_W  16
    #define PANEL_H  16
    #define PANELS_X 2
    #define PANELS_Y 1
    #define WIDTH    (PANEL_W * PANELS_X)   // 32
    #define HEIGHT   (PANEL_H * PANELS_Y)   // 16
    #define NUM_LEDS STRIP1_LENGTH

#elif HARDWARE_TYPE == HARDWARE_CONFIG_DUAL_STRIP
    // Dual LED Strip Configuration (BTF-LIGHTING WS2815 300px cut in half)
    #define STRIP1_PIN 26               // GPIO 26 (D26)
    #define STRIP1_LENGTH 150           // First LED strip length (half of 300)
    #define STRIP2_PIN 27               // GPIO 27 (D27)  
    #define STRIP2_LENGTH 150           // Second LED strip length (half of 300)
    #define STRIP2_ENABLED true
    #define HAS_MOTION_SENSOR true
    #define MOTION_SENSOR_PIN 13        // GPIO 13 (D13)
    #define IS_MATRIX_MODE false
    
    // Matrix compatibility (strips treated as linear)
    #define PIN_DATA STRIP1_PIN
    #define WIDTH    STRIP1_LENGTH
    #define HEIGHT   1
    #define NUM_LEDS STRIP1_LENGTH
    
    // Panel definitions for compatibility (not used in strip mode)
    #define PANEL_W  1
    #define PANEL_H  STRIP1_LENGTH
    #define PANELS_X 1
    #define PANELS_Y 1

#elif HARDWARE_TYPE == HARDWARE_CONFIG_QUAD_STRIP
    // Quad LED Strip Configuration (4 strips)
    #define STRIP1_PIN 14               // GPIO 14 
    #define STRIP1_LENGTH 150           // First LED strip length
    #define STRIP2_PIN 25               // GPIO 25
    #define STRIP2_LENGTH 150           // Second LED strip length
    #define STRIP3_PIN 26               // GPIO 26
    #define STRIP3_LENGTH 150           // Third LED strip length
    #define STRIP4_PIN 27               // GPIO 27
    #define STRIP4_LENGTH 150           // Fourth LED strip length
    #define STRIP2_ENABLED true
    #define STRIP3_ENABLED true
    #define STRIP4_ENABLED true
    #define HAS_MOTION_SENSOR false     // No motion sensor in quad mode
    #define MOTION_SENSOR_PIN 0         // Not used
    #define IS_MATRIX_MODE false
    
    // Matrix compatibility (strips treated as linear)
    #define PIN_DATA STRIP1_PIN
    #define WIDTH    STRIP1_LENGTH
    #define HEIGHT   1
    #define NUM_LEDS STRIP1_LENGTH
    
    // Panel definitions for compatibility (not used in strip mode)
    #define PANEL_W  1
    #define PANEL_H  STRIP1_LENGTH
    #define PANELS_X 1
    #define PANELS_Y 1

#elif HARDWARE_TYPE == HARDWARE_CONFIG_MIXED
    // Mixed Mode: 32x16 Matrix + Additional Strip
    #define STRIP1_PIN 14
    #define STRIP1_LENGTH 512           // 32x16 matrix
    #define STRIP2_PIN 13
    #define STRIP2_LENGTH 100           // Additional strip
    #define STRIP2_ENABLED true
    #define HAS_MOTION_SENSOR true
    #define MOTION_SENSOR_PIN 27
    #define IS_MATRIX_MODE true         // Strip1 uses matrix XY mapping
    
    // Matrix definitions for Strip1
    #define PIN_DATA STRIP1_PIN
    #define PANEL_W  16
    #define PANEL_H  16
    #define PANELS_X 2
    #define PANELS_Y 1
    #define WIDTH    (PANEL_W * PANELS_X)   // 32
    #define HEIGHT   (PANEL_H * PANELS_Y)   // 16
    #define NUM_LEDS STRIP1_LENGTH

#endif

// Panel Mapping Configuration
#define P1_SERPENTINE 1
#define P1_ORIGIN_TOP 1
#define P1_ORIGIN_LEFT 1

// Default Settings
#define DEFAULT_BRIGHTNESS 70
#define DEFAULT_FRAME_DELAY 18
#define DEFAULT_CYCLE_INTERVAL 10000

// Debug mode
extern bool debugMode;

// WiFi Configuration (from build flags)
#ifndef WIFI_SSID
#define WIFI_SSID "YOUR_WIFI_SSID"
#endif

#ifndef WIFI_PASSWORD  
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"
#endif

#ifndef OTA_HOSTNAME
#define OTA_HOSTNAME "esp32-lights"
#endif

#ifndef OTA_PASSWORD
#define OTA_PASSWORD "ledmatrix123"
#endif

// WiFi Settings
#define WIFI_CHECK_INTERVAL 30000  // Check WiFi every 30 seconds

// Game Configuration
#define BRICK_W 2
#define BRICK_H 2
#define BRICK_COLS (WIDTH / BRICK_W)     // 16
#define BRICK_ROWS 6                     // 6 rows => 12 px tall