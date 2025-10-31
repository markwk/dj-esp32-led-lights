# 🤖 ESP32 VJ System - Technical Guide for AI & Human Agents

This document provides a comprehensive technical overview for AI coding agents and human developers working on the ESP32 VJ System. It covers architecture, patterns, conventions, and development workflows.

## 📋 System Overview

### Core Architecture
```
ESP32 VJ System (Professional LED Visual Controller)
├── Hardware Layer (ESP32 + WS2812B LEDs)
├── Configuration Layer (Hardware abstraction)
├── Visual Engine (6 distinct modes)
├── Network Layer (WiFi + OTA + Web Server)
├── Memory Management (Real-time monitoring)
└── User Interface (Web + Serial)
```

### Key Specifications
- **Platform**: ESP32 (240MHz, 320KB RAM, 4MB Flash)
- **Memory Usage**: 70.4% Flash, 15.6% RAM (optimized)
- **LED Support**: Matrix (32x16) and Dual Strip (150+150) configurations
- **Network**: WiFi 2.4GHz, OTA updates, mDNS hostnames
- **Performance**: 50+ FPS, <100ms web response
- **Visual Modes**: 6 professional modes with beat synchronization

## 🏗️ Code Architecture

### Directory Structure
```
esp32-lights/
├── src/                          # Core implementation
│   ├── main.cpp                  # System initialization & main loop
│   ├── config.h                  # Hardware configuration defines
│   ├── web_server.cpp           # HTTP server & VJ interface
│   ├── memory_monitor.cpp       # Real-time memory tracking
│   ├── wifi_manager.cpp         # Network & OTA management
│   ├── serial_commands.cpp      # Debug & development interface
│   ├── multi_strip.cpp          # Hardware abstraction layer
│   ├── led_matrix.cpp           # Matrix-specific functions
│   ├── display_modes.cpp        # Mode orchestration
│   ├── rainbow_mode.cpp         # Multi-wave pattern algorithms
│   ├── arrow_mode.cpp           # Convergence visualization
│   ├── text_mode.cpp            # Dynamic text sequences
│   ├── eye_mode.cpp             # Realistic eye simulation
│   ├── physics_mode.cpp         # Bouncing ball simulation
│   ├── breakout_mode.cpp        # Interactive game
│   ├── motion_sensor.cpp        # PIR sensor integration
│   └── font.cpp                 # 5x7 bitmap font rendering
├── include/                      # Header files
├── plans/                        # Strategic documentation
│   └── system-analysis-and-roadmap.md
├── platformio.ini               # Build & deployment configuration
├── README.md                    # User documentation
└── AGENTS.md                    # This technical guide
```

### Configuration System

#### Hardware Configuration (`config.h`)
```cpp
// Hardware type selection
#define HARDWARE_CONFIG_MATRIX_32x16    1
#define HARDWARE_CONFIG_DUAL_STRIP      2
#define HARDWARE_TYPE HARDWARE_CONFIG_DUAL_STRIP  // Set at compile time

// Matrix configuration
#define WIDTH  32
#define HEIGHT 16
#define NUM_LEDS (WIDTH * HEIGHT)

// Dual strip configuration  
#define STRIP1_LENGTH 150
#define STRIP2_LENGTH 150
#define STRIP2_ENABLED true
```

#### Build Configuration (`platformio.ini`)
```ini
# Matrix board environment
[env:esp32dev]
build_flags = 
    -DHARDWARE_TYPE=HARDWARE_CONFIG_MATRIX_32x16
    -DOTA_HOSTNAME="esp32-lights"

# Dual strip board environment
[env:esp32dev-dualstrip]
build_flags = 
    -DHARDWARE_TYPE=HARDWARE_CONFIG_DUAL_STRIP
    -DOTA_HOSTNAME="esp32-lights-dual"

# OTA environments for wireless updates
[env:esp32dev-ota]
upload_protocol = espota
upload_port = esp32-lights.local
upload_flags = --auth=ledmatrix123

[env:esp32dev-dualstrip-ota]
upload_protocol = espota
upload_port = esp32-lights-dual.local
upload_flags = --auth=ledmatrix123
```

## 🎨 Visual Mode System

### Mode Architecture Pattern
Each visual mode follows this standard pattern:

```cpp
// Mode lifecycle functions
void initModeX();           // One-time initialization
void updateModeX();         // Frame-by-frame logic updates
void drawModeX();           // Rendering to LED buffer

// Context-aware overloads (for motion sensor integration)
void updateModeX(const ModeContext* context);
void drawModeX(const ModeContext* context);
```

### Mode Context System
```cpp
struct ModeContext {
    uint32_t frameTime;          // Current timestamp
    bool motionDetected;         // PIR sensor state
    uint32_t timeSinceMotion;    // Motion fade timing
    float brightnessMultiplier;  // Dynamic brightness
    uint16_t currentBPM;         // Beat synchronization
};
```

### Hardware Abstraction
```cpp
#if HARDWARE_TYPE == HARDWARE_CONFIG_DUAL_STRIP
    // Strip-specific implementation
    multiStrip.setStripPixel(1, i, color);
    multiStrip.setStripPixel(2, i, color);
#else
    // Matrix-specific implementation  
    setXY(x, y, color);
#endif
```

## 🌈 Advanced Pattern Algorithms

### Multi-Wave Mathematics (Rainbow Mode)
```cpp
// Three-layer wave system for visual complexity
float wave1 = sin(phase * 3.0f);                    // High frequency detail
float wave2 = sin(phase * 1.2f + PI * 0.5f);        // Medium frequency flow  
float wave3 = cos(phase * 0.8f + PI);               // Low frequency base

// Combined wave interference
float combinedWave = (wave1 * 0.4f + wave2 * 0.4f + wave3 * 0.2f);

// Dynamic color calculation
uint16_t hue = baseHue + 
               (i * 350) +                         // Position gradient
               (uint16_t)(wave1 * 8000) +          // Fast wave modulation
               (uint16_t)(wave2 * 4000) +          // Medium wave modulation
               (uint16_t)(wave3 * 2000);           // Slow wave base
```

### HSV Color Science
```cpp
// Professional color management
uint32_t HSV16toRGB(uint16_t hue, uint8_t saturation, uint8_t brightness) {
    return multiStrip.HSV16(hue, saturation, brightness);
}

// Dynamic brightness with wave modulation
float brightnessFactor = 0.7f + 0.3f * combinedWave;
uint8_t brightness = (uint8_t)(baseValue * brightnessFactor);

// Variable saturation for depth
uint8_t saturation = (uint8_t)(200 + 55 * sin(phase * 2.5f));
```

### Convergence Visualization (Arrow Mode)
```cpp
// Distance-based convergence calculation
float distFromCenter = abs(i - centerPos);
float maxDist = centerPos;
float convergence = 1.0f - (distFromCenter / maxDist); // 1.0 at center, 0.0 at edges

// Multi-frequency wave interference
float wave1 = sin((timeBase * speedFactor * 2.0f) - (distFromCenter * 0.3f));
float wave2 = cos((timeBase * speedFactor * 1.5f) - (distFromCenter * 0.2f));
float wave3 = sin((timeBase * speedFactor * 0.8f) + (distFromCenter * 0.15f));

// Dynamic brightness calculation
float brightnessFactor = convergence * 0.6f + (0.4f * (1.0f + waveIntensity) / 2.0f);
```

## 🔧 Memory Management

### Real-Time Monitoring System
```cpp
struct MemoryInfo {
    size_t freeHeap;
    size_t totalHeap;
    size_t flashUsed;
    size_t flashTotal;
    MemoryStatus status;
};

// Automatic threshold monitoring
void checkMemoryThresholds() {
    float heapUsage = getHeapUsagePercent();
    if (heapUsage > MEMORY_WARNING_THRESHOLD_PERCENT) {
        logMemoryWarning("High heap usage", heapUsage);
    }
}
```

### Optimization Patterns
```cpp
// String optimization - avoid dynamic allocation
void parseVJScript(const String& script) {
    // Pre-allocate string buffers
    static String commandBuffer;
    commandBuffer.reserve(64);
    
    // Use string views where possible
    int pos = script.indexOf(' ');
    String command = script.substring(0, pos);
    
    // Clear buffers after use
    commandBuffer = "";
}
```

## 🌐 Network Architecture

### WiFi Management
```cpp
// Auto-reconnection with exponential backoff
class WiFiManager {
    void maintainConnection();
    void handleReconnection();
    void startOTA();
    void configureAP();
};

// mDNS hostname registration
void setupmDNS() {
    String hostname = OTA_HOSTNAME;
    MDNS.begin(hostname.c_str());
    MDNS.addService("http", "tcp", 80);
}
```

### Web Server Architecture
```cpp
// RESTful API endpoints
server.on("/api/mode/set", HTTP_POST, handleModeSet);
server.on("/api/brightness/set", HTTP_POST, handleBrightnessSet);
server.on("/api/script/execute", HTTP_POST, handleScriptExecute);
server.on("/api/status", HTTP_GET, handleStatusGet);

// Real-time status updates
void sendStatusUpdate() {
    DynamicJsonDocument doc(1024);
    doc["mode"] = currentDisplayMode;
    doc["brightness"] = currentBrightness;
    doc["memory"]["heap"] = ESP.getFreeHeap();
    doc["memory"]["flash"] = ESP.getSketchSize();
    String response;
    serializeJson(doc, response);
    request->send(200, "application/json", response);
}
```

### OTA Security
```cpp
// Secure OTA with authentication
void setupOTA() {
    ArduinoOTA.setPassword(OTA_PASSWORD);
    ArduinoOTA.setHostname(OTA_HOSTNAME);
    
    ArduinoOTA.onStart([]() {
        String type = (ArduinoOTA.getCommand() == U_FLASH) ? "sketch" : "filesystem";
        Serial.println("Start updating " + type);
    });
    
    ArduinoOTA.onError([](ota_error_t error) {
        Serial.printf("Error[%u]: ", error);
        if (error == OTA_AUTH_ERROR) Serial.println("Auth Failed");
        // Handle other errors...
    });
}
```

## 🎵 VJ Script Engine

### Command Parser
```cpp
// Script syntax: command parameters duration
// Example: "rainbow 20beats" or "text('HELLO') 10beats"

struct VJCommand {
    String command;
    String parameters;
    uint32_t durationMs;
    bool isCustomText;
    String textSequence[20];
    int wordCount;
};

// Parsing algorithm
VJCommand parseCommand(const String& line) {
    VJCommand cmd;
    
    // Handle custom text syntax: text('word1,word2,word3')
    if (line.startsWith("text(")) {
        cmd.isCustomText = true;
        int start = line.indexOf("'") + 1;
        int end = line.lastIndexOf("'");
        String textContent = line.substring(start, end);
        
        // Parse comma-separated words
        parseTextSequence(textContent, cmd.textSequence, cmd.wordCount);
    }
    
    return cmd;
}
```

### Beat Synchronization
```cpp
// BPM to milliseconds conversion
uint32_t beatsToMs(int beats, uint16_t bpm) {
    return (beats * 60000UL) / bpm;
}

// Script execution timing
void executeVJScript(const String& script, uint16_t bpm) {
    auto commands = parseScript(script);
    
    for (auto& cmd : commands) {
        uint32_t duration = beatsToMs(cmd.beats, bpm);
        executeCommand(cmd, duration);
        delay(duration);
    }
}
```

## 🔍 Development Patterns

### Error Handling
```cpp
// Graceful degradation pattern
bool tryInitializeHardware() {
    if (!multiStrip.begin()) {
        Serial.println("WARNING: LED initialization failed, using safe mode");
        return false;
    }
    return true;
}

// Memory-safe operations
void safeStringOperation(String& target, const String& source) {
    if (ESP.getFreeHeap() < 1024) {
        Serial.println("WARNING: Low memory, skipping string operation");
        return;
    }
    target = source;
}
```

### Debugging Patterns
```cpp
// Conditional debug output
#ifdef DEBUG_MODE
    #define DEBUG_PRINT(x) Serial.print(x)
    #define DEBUG_PRINTLN(x) Serial.println(x)
#else
    #define DEBUG_PRINT(x)
    #define DEBUG_PRINTLN(x)
#endif

// Memory debugging
void debugMemoryUsage(const char* context) {
    DEBUG_PRINT("Memory at ");
    DEBUG_PRINT(context);
    DEBUG_PRINT(": ");
    DEBUG_PRINT(ESP.getFreeHeap());
    DEBUG_PRINTLN(" bytes free");
}
```

### Performance Monitoring
```cpp
// Frame rate measurement
void measureFrameRate() {
    static uint32_t lastFrameTime = 0;
    static uint32_t frameCount = 0;
    static uint32_t lastReport = 0;
    
    uint32_t now = millis();
    frameCount++;
    
    if (now - lastReport > 5000) { // Report every 5 seconds
        float fps = frameCount * 1000.0f / (now - lastReport);
        Serial.printf("Frame rate: %.1f FPS\n", fps);
        frameCount = 0;
        lastReport = now;
    }
}
```

## 🧪 Testing Strategies

### Hardware Validation
```cpp
// LED hardware test
void testLEDHardware() {
    Serial.println("Testing LED hardware...");
    
    // Test all LEDs red
    multiStrip.fill(multiStrip.RGB(255, 0, 0));
    multiStrip.showAll();
    delay(1000);
    
    // Test all LEDs green
    multiStrip.fill(multiStrip.RGB(0, 255, 0));
    multiStrip.showAll();
    delay(1000);
    
    // Test all LEDs blue
    multiStrip.fill(multiStrip.RGB(0, 0, 255));
    multiStrip.showAll();
    delay(1000);
    
    multiStrip.clearAll();
    multiStrip.showAll();
    
    Serial.println("LED hardware test complete");
}
```

### Network Validation
```cpp
// WiFi connectivity test
bool validateNetworkConnection() {
    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("ERROR: WiFi not connected");
        return false;
    }
    
    Serial.print("WiFi connected to: ");
    Serial.println(WiFi.SSID());
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
    Serial.print("Signal strength: ");
    Serial.print(WiFi.RSSI());
    Serial.println(" dBm");
    
    return true;
}
```

### Memory Validation
```cpp
// Memory leak detection
void validateMemoryStability() {
    size_t initialHeap = ESP.getFreeHeap();
    
    // Run intensive operations
    for (int i = 0; i < 100; i++) {
        String testString = "Memory test iteration " + String(i);
        processVJCommand(testString);
        delay(10);
    }
    
    size_t finalHeap = ESP.getFreeHeap();
    long memoryDiff = (long)finalHeap - (long)initialHeap;
    
    Serial.printf("Memory change: %ld bytes\n", memoryDiff);
    
    if (abs(memoryDiff) > 1024) {
        Serial.println("WARNING: Potential memory leak detected");
    }
}
```

## 🚀 Development Workflow

### Build Commands
```bash
# Development builds
pio run --environment esp32dev                    # Matrix board
pio run --environment esp32dev-dualstrip         # Dual strip board

# Production uploads (initial USB)
pio run --target upload --environment esp32dev                    # Matrix USB
pio run --target upload --environment esp32dev-dualstrip         # Dual strip USB

# OTA updates (after initial setup)
pio run --target upload --environment esp32dev-ota                # Matrix OTA
pio run --target upload --environment esp32dev-dualstrip-ota     # Dual strip OTA

# Monitoring
pio device monitor                                # Serial debugging
```

### Code Conventions
```cpp
// File naming: snake_case.cpp
// Function naming: camelCase
// Variable naming: camelCase
// Constants: UPPER_SNAKE_CASE
// Classes: PascalCase

// Header guards
#ifndef MODE_NAME_H
#define MODE_NAME_H
// ... content ...
#endif

// Function documentation
/**
 * @brief Updates rainbow mode with multi-wave algorithm
 * @param context Optional context for motion-reactive behavior
 */
void updateRainbowMode(const ModeContext* context = nullptr);
```

### Git Workflow
```bash
# Feature development
git checkout -b feature/new-visual-mode
# ... implement feature ...
git add .
git commit -m "Add new visual mode with advanced algorithms

- Implement wave interference patterns
- Add motion-reactive brightness
- Optimize memory usage

🤖 Generated with [Claude Code](https://claude.ai/code)

Co-Authored-By: Claude <noreply@anthropic.com>"

# Integration
git checkout main
git merge feature/new-visual-mode
```

## 📊 Performance Guidelines

### Memory Management
- **Flash Target**: <65% usage (currently 70.4%)
- **RAM Target**: <20% usage (currently 15.6%)
- **String Operations**: Minimize dynamic allocation
- **Buffer Management**: Pre-allocate where possible

### Network Performance
- **Response Time**: <100ms for web interface
- **OTA Timeout**: 10 minutes maximum
- **WiFi Reconnection**: Exponential backoff
- **mDNS Resolution**: <5 second timeout

### Visual Performance
- **Frame Rate**: >30 FPS sustained
- **Mode Switching**: <500ms transition
- **VJ Script Execution**: Real-time without dropped frames
- **Memory Allocation**: Zero allocation in render loops

## 🔧 Extension Points

### Adding New Visual Modes
1. Create `new_mode.cpp` and `new_mode.h`
2. Implement standard lifecycle functions
3. Add hardware-specific rendering paths
4. Update `display_modes.cpp` mode registry
5. Add serial commands and web interface controls
6. Document in README and update mode count

### Hardware Integration
1. Define hardware configuration in `config.h`
2. Add build environment in `platformio.ini`
3. Implement hardware abstraction in `multi_strip.cpp`
4. Update coordinate mapping functions
5. Test cross-platform visual algorithms

### Network Features
1. Add HTTP endpoints in `web_server.cpp`
2. Implement JSON response structures
3. Update web interface HTML/JavaScript
4. Add serial command equivalents
5. Document API in README

## 🎯 Strategic Architecture Decisions

### Cross-Platform Visual Engine
- **Decision**: Single codebase supports matrix and strip hardware
- **Rationale**: Reduces maintenance, ensures feature parity
- **Implementation**: Hardware abstraction with compile-time configuration

### Real-Time Memory Monitoring
- **Decision**: Continuous memory tracking with automatic alerts
- **Rationale**: Prevents system crashes, enables proactive optimization
- **Implementation**: Background monitoring with configurable thresholds

### Professional Color Science
- **Decision**: HSV color space with gamma correction
- **Rationale**: Superior visual quality, industry-standard color management
- **Implementation**: Hardware-accelerated HSV conversion via Adafruit library

### Beat-Synchronized Visual Engine
- **Decision**: BPM-based timing system for all visual modes
- **Rationale**: Enables professional VJ performances, temporal coherence
- **Implementation**: Millisecond conversion with frame-accurate timing

## 📚 Resources & References

### Technical Documentation
- [ESP32 Technical Reference](https://www.espressif.com/sites/default/files/documentation/esp32_technical_reference_manual_en.pdf)
- [WS2812B Datasheet](https://cdn-shop.adafruit.com/datasheets/WS2812B.pdf)
- [Adafruit NeoPixel Library](https://github.com/adafruit/Adafruit_NeoPixel)
- [PlatformIO Documentation](https://docs.platformio.org/)

### Visual Mathematics
- [HSV Color Space](https://en.wikipedia.org/wiki/HSL_and_HSV)
- [Wave Interference Patterns](https://en.wikipedia.org/wiki/Wave_interference)
- [Perlin Noise for Procedural Graphics](https://en.wikipedia.org/wiki/Perlin_noise)

### Network Programming
- [ESP32 WiFi Library](https://github.com/espressif/arduino-esp32/tree/master/libraries/WiFi)
- [ESPAsyncWebServer](https://github.com/me-no-dev/ESPAsyncWebServer)
- [ArduinoOTA](https://github.com/espressif/arduino-esp32/tree/master/libraries/ArduinoOTA)

---

**Last Updated**: 2024-10-31  
**System Version**: 2.0 (Professional VJ System)  
**Memory Usage**: 70.4% Flash, 15.6% RAM  
**Supported Hardware**: ESP32 + Matrix (32x16) + Dual Strip (150+150)

This guide serves as the technical foundation for understanding, maintaining, and extending the ESP32 VJ System. For user-focused documentation, see [README.md](README.md). For strategic planning, see [plans/system-analysis-and-roadmap.md](plans/system-analysis-and-roadmap.md).