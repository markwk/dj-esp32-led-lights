# LED System Upgrades Plan

## 🎯 Overview

This plan outlines the architectural changes needed to upgrade our ESP32 LED Matrix system to support:
- Multiple LED strips on a single ESP32
- PIR motion sensor integration
- Debug mode functionality
- Motion-reactive display patterns
- Enhanced web interface with sensor monitoring

**Architecture**: Single ESP32 controlling multiple LED strips + motion sensor

## 📊 Current Architecture Analysis

### Current Strengths
- ✅ Modular display modes (rainbow, arrows, text, breakout)
- ✅ Clean separation between display logic and LED control
- ✅ Web interface with real-time controls
- ✅ WiFi/OTA integration
- ✅ Serial command interface

### Current Limitations
- ❌ Hard-coded single LED matrix configuration
- ❌ No sensor input handling
- ❌ No debug/diagnostic capabilities
- ❌ No support for multiple LED strips
- ❌ No motion-reactive patterns

## 🏗️ Proposed Architecture Changes

### 1. Single ESP32 Multi-Output System

#### Current Structure:
```
Display Modes → led_matrix.cpp → Single NeoPixel Strip (32x16 matrix)
```

#### New Structure:
```
Single ESP32
├── Display Modes → Multi-Strip Controller → LED Strip 1 (GPIO 14)
│                                         → LED Strip 2 (GPIO 13)
├── Motion Sensor (GPIO 27) → Pattern Triggers
└── Web Interface → Controls all strips + shows motion status
```

### 2. Multi-Strip LED Management

#### New Files to Create:
- `include/multi_strip.h` - Multiple strip control
- `src/multi_strip.cpp` - Implementation
- `include/motion_sensor.h` - PIR sensor handling
- `src/motion_sensor.cpp` - Motion detection with interrupts

#### Multi-Strip Architecture:
```cpp
class MultiStripController {
private:
    Adafruit_NeoPixel* strip1;  // Original matrix or strip 1
    Adafruit_NeoPixel* strip2;  // New LED strip 2
    uint16_t strip1Length;
    uint16_t strip2Length;
    
public:
    void init();
    void setStripPixel(uint8_t stripIndex, uint16_t pixelIndex, uint32_t color);
    void showAll();
    void clearAll();
    void setBrightness(uint8_t brightness);
};
```

### 3. Hardware Configuration

#### Hardware Detection:
Simple compile-time or runtime configuration for hardware setup.

```cpp
// Hardware configuration
#define STRIP1_PIN 14           // Original matrix or first strip
#define STRIP1_LENGTH 512       // 32x16 = 512 for matrix, or custom length
#define STRIP2_PIN 13           // Second LED strip
#define STRIP2_LENGTH 100       // Length of second strip
#define MOTION_SENSOR_PIN 27    // PIR motion sensor
#define HAS_MOTION_SENSOR 1     // Enable motion sensor features

struct HardwareConfig {
    uint8_t strip1Pin = STRIP1_PIN;
    uint16_t strip1Length = STRIP1_LENGTH;
    uint8_t strip2Pin = STRIP2_PIN;
    uint16_t strip2Length = STRIP2_LENGTH;
    uint8_t motionPin = MOTION_SENSOR_PIN;
    bool hasMotionSensor = HAS_MOTION_SENSOR;
};
```

### 4. Enhanced Mode System

#### Mode Context with Motion Data:
```cpp
struct ModeContext {
    MultiStripController* strips;
    bool motionDetected;
    uint32_t timeSinceMotion;
    bool debugMode;
    uint32_t frameTime;
};

// Enhanced mode functions
void drawRainbowMultiStrip(ModeContext& context);
void drawArrowsWithMotion(ModeContext& context);
void drawMotionText(ModeContext& context);
void drawBreakoutDualStrip(ModeContext& context);

// New motion-reactive modes
void drawMotionWave(ModeContext& context);      // Wave pattern on motion
void drawMotionPulse(ModeContext& context);     // Pulse between strips
void drawMotionChase(ModeContext& context);     // Chase pattern on detection
```

### 5. Motion Sensor Integration

#### PIR Sensor Implementation:
- **Pin**: GPIO 27 (keeping GPIO 14 for LED Strip 1, GPIO 13 for Strip 2)
- **Detection**: Interrupt-based with debouncing
- **Integration**: Motion state available to all display modes

```cpp
class MotionSensor {
private:
    uint8_t pin;
    volatile bool motionDetected;
    uint32_t lastMotionTime;
    uint32_t debounceTime = 500; // ms
    static MotionSensor* instance; // For interrupt handling
    
public:
    void init(uint8_t sensorPin);
    bool isMotionDetected();
    uint32_t getTimeSinceLastMotion();
    void handleInterrupt();
    static void IRAM_ATTR motionISR();
};
```

### 6. Debug Mode System

#### Debug Features:
- **LED Strip Testing** - Individual strip control and pixel testing
- **Motion Sensor Status** - Real-time detection with timing
- **Performance Metrics** - Frame rate, memory usage, strip update timing
- **Hardware Diagnostics** - Strip connectivity, sensor responsiveness

#### Web Interface Additions:
```html
<!-- Debug Panel -->
<div class="debug-card" id="debugPanel" style="display: none;">
    <h2>🔧 Debug Mode</h2>
    <div class="debug-controls">
        <button onclick="testStrip(1)">Test Strip 1</button>
        <button onclick="testStrip(2)">Test Strip 2</button>
        <button onclick="testMotion()">Test Motion Sensor</button>
        <div class="sensor-status">
            Motion: <span id="motionStatus">No Motion</span><br>
            Last Motion: <span id="lastMotion">Never</span>
        </div>
        <div class="strip-info">
            Strip 1: <span id="strip1Info">512 LEDs</span><br>
            Strip 2: <span id="strip2Info">100 LEDs</span>
        </div>
    </div>
</div>
```

## 🔄 Implementation Phases

### Phase 1: Multi-Strip Foundation (Priority: High)
1. Create `multi_strip.cpp/h` for dual LED strip control
2. Update `config.h` with hardware pin definitions
3. Modify existing modes to work with multi-strip controller
4. Test backward compatibility with single strip setup

### Phase 2: Motion Sensor Integration (Priority: High)
1. Create `motion_sensor.cpp/h` with interrupt handling
2. Add motion detection to main loop
3. Update web interface to show motion status
4. Test PIR sensor responsiveness and debouncing

### Phase 3: Enhanced Display Modes (Priority: Medium)
1. Create motion-reactive versions of existing modes
2. Implement new modes that use both strips
3. Add mode switching based on motion detection
4. Test pattern synchronization between strips

### Phase 4: Debug System (Priority: Medium)
1. Add debug mode toggle to web interface
2. Implement individual strip testing
3. Add motion sensor diagnostics
4. Create hardware status reporting

### Phase 5: Advanced Features (Priority: Low)
1. Motion-triggered mode changes
2. Strip-specific pattern customization
3. Advanced motion detection (duration-based patterns)
4. Performance optimizations for dual-strip rendering

## 📁 File Structure Changes

### New Files:
```
include/
├── multi_strip.h          # Multi-strip LED controller
├── motion_sensor.h        # PIR motion sensor handling
└── debug_mode.h          # Debug functionality

src/
├── multi_strip.cpp       # Multi-strip implementation
├── motion_sensor.cpp     # Motion sensor with interrupts
└── debug_mode.cpp        # Debug and testing features
```

### Modified Files:
```
include/config.h           # Add hardware pin definitions and strip config
src/main.cpp              # Initialize multi-strip and motion sensor
src/display_modes.cpp     # Update to use multi-strip controller
src/web_server.cpp        # Add motion status and debug endpoints
src/*_mode.cpp            # Update modes for multi-strip rendering
```

## ⚙️ Configuration Options

### Build Flags:
```ini
# Hardware Configuration
-DSTRIP1_PIN=14            # First LED strip (matrix or strip)
-DSTRIP1_LENGTH=512        # 32x16=512 for matrix, or custom length
-DSTRIP2_PIN=13            # Second LED strip
-DSTRIP2_LENGTH=100        # Length of second strip
-DMOTION_SENSOR_PIN=27     # PIR motion sensor pin
-DHAS_MOTION_SENSOR=1      # Enable motion sensor features
-DDEBUG_MODE=1             # Enable debug features
```

### Runtime Configuration:
- Strip length detection and configuration
- Motion sensor sensitivity (via potentiometers on PIR)
- Debug mode toggle via web interface
- Brightness control for individual strips

## 🧪 Testing Strategy

### Hardware Testing:
1. **Single Strip Compatibility** - Ensure existing setups continue working
2. **Dual Strip Operation** - Test independent and synchronized control
3. **Motion Detection** - Verify PIR sensor responsiveness and timing
4. **GPIO Pin Usage** - Ensure no conflicts between strips and sensor

### Software Testing:
1. **Mode Compatibility** - All existing modes work with multi-strip
2. **Web Interface** - Motion status and debug controls work correctly
3. **Performance** - Maintain smooth frame rates with dual strips
4. **Memory Usage** - Efficient handling of multiple strip objects

## 🔮 Future Enhancements (Single ESP32)

### Potential Additions:
- **Sound Reactive Modes** - Microphone input for audio-responsive patterns
- **Temperature Sensor** - Environmental patterns based on temperature
- **Additional Motion Zones** - Multiple PIR sensors for zone detection
- **Touch Sensors** - Interactive touch-responsive patterns
- **Light Sensor** - Auto-brightness based on ambient light

### Advanced Motion Features:
- **Motion Duration Patterns** - Different patterns for short vs long motion
- **Motion Direction Detection** - Using multiple PIR sensors
- **Motion-Based Mode Switching** - Automatic mode changes on detection
- **Motion History** - Patterns that remember recent motion activity

## 📋 Implementation Checklist

### Phase 1 Tasks:
- [ ] Create `multi_strip.cpp/h` for dual LED control
- [ ] Update `config.h` with hardware pin definitions
- [ ] Modify existing modes to use multi-strip controller
- [ ] Test backward compatibility with single strip

### Phase 2 Tasks:
- [ ] Implement `motion_sensor.cpp/h` with interrupt handling
- [ ] Add motion detection to main loop and web interface
- [ ] Create motion status display and logging
- [ ] Test PIR sensor responsiveness and debouncing

### Phase 3 Tasks:
- [ ] Create motion-reactive versions of existing modes
- [ ] Implement new dual-strip synchronized patterns
- [ ] Add motion-triggered mode switching
- [ ] Test pattern coordination between strips

### Phase 4 Tasks:
- [ ] Add debug mode toggle and panel to web interface
- [ ] Implement individual strip testing functionality
- [ ] Create motion sensor diagnostics and calibration
- [ ] Add hardware status monitoring and reporting

---

## 💡 Key Benefits

This single-ESP32 upgrade will provide:
- **🔧 Simplicity** - One device controls everything
- **💰 Cost Effective** - No additional ESP32 boards needed
- **🎯 Synchronized** - Perfect timing between strips and motion detection
- **🐛 Easy Debugging** - Single device to monitor and troubleshoot
- **🚀 Performance** - Optimized rendering with shared resources
- **📱 Unified Control** - Single web interface for all components

The design maintains all existing functionality while adding powerful new features for motion-reactive LED patterns.