# LED System Upgrades Plan

## 🎯 Overview

This plan outlines the architectural changes needed to upgrade our ESP32 LED Matrix system to support:
- Multiple LED strips/configurations
- PIR motion sensor integration
- Debug mode functionality
- Board-specific configurations
- Enhanced mode system for different hardware setups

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
- ❌ Board configuration is compile-time only
- ❌ Mode system assumes single output device

## 🏗️ Proposed Architecture Changes

### 1. Hardware Abstraction Layer

#### Current Structure:
```
Display Modes → led_matrix.cpp → Single NeoPixel Strip
```

#### New Structure:
```
Display Modes → Hardware Manager → Multiple LED Controllers
                                 → Sensor Manager
                                 → Debug System
```

### 2. Multi-Strip LED Management

#### New Files to Create:
- `include/hardware_manager.h` - Central hardware coordination
- `src/hardware_manager.cpp` - Implementation
- `include/led_controller.h` - Abstract LED interface
- `src/led_controller.cpp` - Multi-strip management
- `include/sensor_manager.h` - Sensor handling
- `src/sensor_manager.cpp` - PIR and future sensors

#### LED Controller Architecture:
```cpp
class LEDController {
    struct StripConfig {
        uint8_t pin;
        uint16_t numLeds;
        uint8_t ledType;
        String name;
    };
    
    // Support multiple strips
    std::vector<StripConfig> strips;
    std::vector<Adafruit_NeoPixel*> stripObjects;
};
```

### 3. Configuration System

#### Board Profiles:
Create board-specific configurations that can be selected at runtime or compile-time.

```cpp
enum BoardType {
    BOARD_MATRIX_32x16,     // Original 32x16 matrix
    BOARD_DUAL_STRIP,       // New board with 2 strips
    BOARD_CUSTOM
};

struct BoardConfig {
    BoardType type;
    std::vector<StripConfig> ledStrips;
    std::vector<SensorConfig> sensors;
    bool hasMotionSensor;
    uint8_t motionSensorPin;
};
```

### 4. Enhanced Mode System

#### Mode Interface Upgrade:
```cpp
struct ModeRenderContext {
    uint8_t stripIndex;
    uint16_t stripLength;
    bool motionDetected;
    uint32_t timeSinceMotion;
    bool debugMode;
};

class DisplayMode {
public:
    virtual void init() = 0;
    virtual void update() = 0;
    virtual void render(ModeRenderContext& context) = 0;
    virtual bool supportsMultiStrip() = 0;
};
```

### 5. Motion Sensor Integration

#### PIR Sensor Implementation:
- **Pin**: GPIO 27 (keeping GPIO 14 for LED data)
- **Detection**: Interrupt-based with debouncing
- **Integration**: Motion state available to all display modes

```cpp
class MotionSensor {
private:
    uint8_t pin;
    volatile bool motionDetected;
    uint32_t lastMotionTime;
    uint32_t debounceTime = 500; // ms
    
public:
    void init(uint8_t sensorPin);
    bool isMotionDetected();
    uint32_t getTimeSinceLastMotion();
    void attachInterrupt();
};
```

### 6. Debug Mode System

#### Debug Features:
- **LED Strip Testing** - Individual strip control
- **Sensor Status** - Real-time motion detection display
- **Performance Metrics** - Frame rate, memory usage
- **Hardware Diagnostics** - Strip connectivity, sensor status

#### Web Interface Additions:
```html
<!-- Debug Panel -->
<div class="debug-card" id="debugPanel" style="display: none;">
    <h2>🔧 Debug Mode</h2>
    <div class="debug-controls">
        <button onclick="testStrip(0)">Test Strip 1</button>
        <button onclick="testStrip(1)">Test Strip 2</button>
        <div class="sensor-status">
            Motion: <span id="motionStatus">No Motion</span>
        </div>
        <div class="performance-metrics">
            FPS: <span id="fpsDisplay">0</span>
            Memory: <span id="memoryUsage">0</span>
        </div>
    </div>
</div>
```

## 🔄 Implementation Phases

### Phase 1: Hardware Abstraction (Priority: High)
1. Create `hardware_manager.cpp/h`
2. Implement `LEDController` class
3. Add board configuration system
4. Update existing modes to use new LED interface

### Phase 2: Motion Sensor Integration (Priority: High)
1. Create `sensor_manager.cpp/h`
2. Implement PIR sensor handling with interrupts
3. Add motion state to mode rendering context
4. Create motion-responsive mode variants

### Phase 3: Multi-Strip Support (Priority: Medium)
1. Extend `LEDController` for multiple strips
2. Update display modes to support multi-strip rendering
3. Add strip-specific configuration options
4. Test dual-strip board configuration

### Phase 4: Debug System (Priority: Medium)
1. Create debug mode infrastructure
2. Add web interface debug panel
3. Implement hardware diagnostics
4. Add performance monitoring

### Phase 5: Enhanced Modes (Priority: Low)
1. Create motion-reactive modes
2. Implement strip-synchronized patterns
3. Add advanced configuration options
4. Create board-specific optimizations

## 📁 File Structure Changes

### New Files:
```
include/
├── hardware_manager.h      # Central hardware coordination
├── led_controller.h        # Multi-strip LED management
├── sensor_manager.h        # Motion sensor and future sensors
├── board_config.h          # Board-specific configurations
└── debug_mode.h           # Debug functionality

src/
├── hardware_manager.cpp
├── led_controller.cpp
├── sensor_manager.cpp
├── board_config.cpp
└── debug_mode.cpp
```

### Modified Files:
```
include/config.h           # Add board selection and debug flags
src/main.cpp              # Initialize new hardware manager
src/display_modes.cpp     # Update to use hardware manager
src/web_server.cpp        # Add debug endpoints and motion status
src/*_mode.cpp            # Update modes for new rendering context
```

## ⚙️ Configuration Options

### Build Flags:
```ini
# Board Selection
-DBOARD_TYPE=BOARD_DUAL_STRIP

# Debug Mode
-DDEBUG_MODE=1

# Motion Sensor
-DMOTION_SENSOR_PIN=27
-DMOTION_SENSOR_ENABLED=1

# LED Strips
-DSTRIP1_PIN=14
-DSTRIP1_LENGTH=100
-DSTRIP2_PIN=13
-DSTRIP2_LENGTH=150
```

### Runtime Configuration:
- Board type detection via web interface
- Dynamic strip configuration
- Debug mode toggle
- Motion sensitivity adjustment

## 🧪 Testing Strategy

### Hardware Testing:
1. **Single Strip Compatibility** - Ensure existing 32x16 matrix works
2. **Dual Strip Operation** - Test independent strip control
3. **Motion Detection** - Verify PIR sensor responsiveness
4. **Debug Functionality** - Test all diagnostic features

### Software Testing:
1. **Mode Compatibility** - All existing modes work with new system
2. **Web Interface** - New debug controls function correctly
3. **Performance** - No degradation in frame rates
4. **Memory Usage** - Efficient resource utilization

## 🔮 Future Enhancements

### Potential Additions:
- **Sound Reactive Modes** - Microphone input integration
- **Temperature Sensor** - Environmental response patterns
- **Multiple Motion Zones** - Multi-sensor motion tracking
- **Wireless Strip Sync** - ESP-NOW for coordinated displays
- **Mobile App** - Native iOS/Android control app

## 📋 Implementation Checklist

### Phase 1 Tasks:
- [ ] Create hardware manager architecture
- [ ] Implement LED controller abstraction
- [ ] Add board configuration system
- [ ] Update existing modes for new interface
- [ ] Test backward compatibility

### Phase 2 Tasks:
- [ ] Implement PIR sensor handling
- [ ] Add motion state to rendering context
- [ ] Create motion-responsive mode variants
- [ ] Update web interface with motion status

### Phase 3 Tasks:
- [ ] Extend for multiple LED strips
- [ ] Test dual-strip configuration
- [ ] Add strip-specific controls to web interface
- [ ] Validate new board hardware

### Phase 4 Tasks:
- [ ] Create debug mode infrastructure
- [ ] Implement hardware diagnostics
- [ ] Add debug panel to web interface
- [ ] Add performance monitoring

---

## 💡 Key Benefits

This architectural upgrade will provide:
- **🔧 Flexibility** - Support for various hardware configurations
- **📈 Scalability** - Easy addition of new sensors and LED strips
- **🐛 Debuggability** - Comprehensive diagnostic capabilities
- **🔄 Maintainability** - Clean separation of hardware and display logic
- **🚀 Performance** - Optimized rendering for different hardware setups

The modular design ensures that existing functionality remains intact while providing a robust foundation for future enhancements.