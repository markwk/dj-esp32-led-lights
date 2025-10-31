#pragma once

// LED Matrix Configuration
#define PIN_DATA 14
#define PANEL_W  16
#define PANEL_H  16
#define PANELS_X 2
#define PANELS_Y 1
#define WIDTH    (PANEL_W * PANELS_X)   // 32
#define HEIGHT   (PANEL_H * PANELS_Y)   // 16
#define NUM_LEDS (WIDTH * HEIGHT)

// Panel Mapping Configuration
#define P1_SERPENTINE 1
#define P1_ORIGIN_TOP 1
#define P1_ORIGIN_LEFT 1

// Default Settings
#define DEFAULT_BRIGHTNESS 70
#define DEFAULT_FRAME_DELAY 18
#define DEFAULT_CYCLE_INTERVAL 10000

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