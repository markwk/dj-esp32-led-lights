# 🎛️ ESP32 VJ System - Professional LED Visual Controller

A comprehensive ESP32-based VJ (Video Jockey) system with 6 distinct visual modes, professional web interface, and advanced LED control for both matrix displays and strip installations.

![ESP32 LED Matrix](https://img.shields.io/badge/ESP32-VJ%20System-blue?style=for-the-badge&logo=espressif)
![PlatformIO](https://img.shields.io/badge/PlatformIO-Compatible-orange?style=for-the-badge&logo=platformio)
![WiFi OTA](https://img.shields.io/badge/WiFi-OTA%20Updates-green?style=for-the-badge&logo=wifi)
![VJ Ready](https://img.shields.io/badge/VJ-Ready-purple?style=for-the-badge&logo=music)
![Memory Monitored](https://img.shields.io/badge/Memory-Monitored-red?style=for-the-badge&logo=chart-line)

## ✨ Current Capabilities

### 🎵 Professional VJ Engine
- **6 Visual Modes** with distinct purposes and aesthetics
- **Beat-Synchronized Animations** (60-200 BPM range)
- **Real-time Script Execution** with live progress tracking
- **Professional Web Interface** optimized for live performance
- **Memory Monitoring** with automatic alerts and optimization
- **Cross-Platform Support** for LED matrix and strip configurations

### 🎨 Visual Mode Portfolio

#### 1. 🌈 Rainbow Waves
- **Complex multi-directional flow patterns**
- **Bidirectional wave movement** with sparkles
- **Dynamic color evolution** and variance
- **Perfect for**: Ambient lighting, background visuals, energy buildup

#### 2. ➡️ Arrow Flow  
- **Inward-pointing directional animations**
- **Color-cycling effects**
- **Synchronized movement patterns**
- **Perfect for**: Transitions, focus direction, beat emphasis

#### 3. ✨ Text Twinkle
- **Word-based color generation** from text content
- **Gentle twinkling effects** with sparkles
- **Dynamic text sequences** with beat timing
- **Perfect for**: Messages, announcements, lyric display

#### 4. 🧱 Breakout Game
- **Interactive brick-breaking simulation**
- **Colorful animated gameplay**
- **Auto-reset functionality**
- **Perfect for**: Entertainment, audience engagement, interactive demos

#### 5. 👁️ Eye Gaze
- **Realistic eye simulation** with natural movement
- **Organic blinking patterns** (2-6 second intervals)
- **Authentic eye colors** (blue, green, brown, hazel)
- **Perfect for**: Hypnotic effects, human connection, dramatic pauses

#### 6. ⚽ Physics Ball
- **Realistic bouncing simulation** with gravity
- **Collision detection** and damping effects
- **Color-changing trails** and effects
- **Perfect for**: Dynamic movement, physics demos, energetic sequences

## 🛠️ Hardware Configurations

### Standard Configuration: LED Matrix (Recommended)
```
ESP32 Dev Board + 32x16 LED Matrix (two 16x16 WS2812B panels)
├── Data Pin: GPIO 14
├── Power: 5V (adequate power supply required)
├── Hostname: esp32-lights.local
└── Use Cases: Wall displays, art installations, VJ screens
```

### Extended Configuration: Dual LED Strips
```
ESP32 Dev Board + Two LED Strips + PIR Motion Sensor
├── Strip 1: GPIO 14 (150 LEDs)
├── Strip 2: GPIO 13 (150 LEDs)  
├── Motion: GPIO 27 (PIR sensor)
├── Hostname: esp32-lights-dual.local
└── Use Cases: Room lighting, under-cabinet lights, ambient systems
```

### Future Configuration: Mixed Setup
```
32x16 Matrix + Additional Strip + Motion Sensor
└── Best of both worlds: Precision display + ambient lighting
```

## 🚀 Installation & Setup

### Prerequisites
- **PlatformIO CLI** or **PlatformIO IDE** ([Installation Guide](https://platformio.org/install/cli))
- **ESP32 development board(s)** (ESP32 DevKit v1 recommended)
- **WS2812B LED hardware** (matrix panels or LED strips)
- **WiFi network** (2.4GHz - ESP32 limitation)
- **USB cables** for initial programming
- **Adequate power supply** (5V, calculate 60mA per LED max)

### Multi-Board Setup Strategy

This system supports multiple ESP32 boards on the same network, each with unique hostnames and configurations:

| Board Type | Hostname | Environment | Use Case |
|------------|----------|-------------|----------|
| **Matrix Board** | `esp32-lights.local` | `esp32dev` | Wall displays, art installations |
| **Dual Strip Board** | `esp32-lights-dual.local` | `esp32dev-dualstrip` | Ambient lighting, under-cabinet |
| **Future Boards** | `esp32-lights-N.local` | Custom environments | Expandable system |

### 📋 Initial Setup (First Time - USB Required)

#### 1. Clone & Configure WiFi
```bash
git clone [repository-url]
cd esp32-lights

# Edit WiFi credentials in platformio.ini (applies to all boards)
[env:esp32dev]
build_flags = 
    -DWIFI_SSID="YourNetworkName"
    -DWIFI_PASSWORD="YourPassword"
    -DOTA_PASSWORD="ledmatrix123"  # Change this for security
```

#### 2. Choose Board Configuration & Initial Upload
```bash
# Connect ESP32 via USB, then:

# For LED Matrix Board (32x16)
pio run --environment esp32dev --target upload

# For Dual LED Strip Board  
pio run --environment esp32dev-dualstrip --target upload

# Monitor serial output to confirm WiFi connection
pio device monitor
```

#### 3. Verify Network Discovery
```bash
# Test that boards are discoverable on network
ping esp32-lights.local
ping esp32-lights-dual.local

# Access web interfaces
open http://esp32-lights.local/          # Matrix board
open http://esp32-lights-dual.local/     # Dual strip board
```

### 🔄 OTA Updates (After Initial Setup)

Once boards are on WiFi, all future updates can be done wirelessly:

#### Matrix Board OTA
```bash
# Update matrix board remotely
pio run --target upload --environment esp32dev-ota
```

#### Dual Strip Board OTA
```bash
# Update dual strip board remotely  
pio run --target upload --environment esp32dev-dualstrip-ota
```

### 🌐 Network Configuration

#### Hostname Resolution
- **mDNS enabled** - boards auto-register `.local` hostnames
- **Unique identifiers** prevent conflicts between multiple boards
- **Fallback to IP** if hostname resolution fails

#### Security Considerations
```ini
# In platformio.ini - customize for your installation
build_flags = 
    -DOTA_PASSWORD="your-secure-password"  # Change default!
    -DWIFI_SSID="YourNetwork"
    -DWIFI_PASSWORD="YourWiFiPassword"
```

#### Multiple Network Support
```cpp
// Advanced: Multiple WiFi credentials (edit wifi_manager.cpp)
struct WiFiCredential {
  const char* ssid;
  const char* password;
};

WiFiCredential networks[] = {
  {"HomeNetwork", "password1"},
  {"OfficeNetwork", "password2"},
  // Add more as needed
};
```

### 🔧 Network Troubleshooting

#### Board Not Discoverable
```bash
# 1. Check board is connected to WiFi (serial monitor)
pio device monitor

# 2. Find IP address manually
nmap -sn 192.168.1.0/24 | grep esp32

# 3. Access via IP if hostname fails
open http://192.168.1.XXX/
```

#### OTA Authentication Failed
```bash
# Check OTA password in platformio.ini matches board configuration
# Default password: "ledmatrix123"
# Update both sides if changed
```

#### WiFi Connection Issues
- **2.4GHz Only**: ESP32 doesn't support 5GHz networks
- **WPA2 Personal**: Most secure supported authentication
- **Signal Strength**: Place boards within good WiFi range
- **Network Congestion**: Avoid channels 1, 6, 11 if crowded

### 📱 Access Methods

#### Web Interface (Primary)
```bash
# Direct hostname access (recommended)
http://esp32-lights.local/
http://esp32-lights-dual.local/

# IP address fallback
http://192.168.1.XXX/
```

#### Serial Interface (Development/Debug)
```bash
# Connect via USB for debugging
pio device monitor

# Available commands:
h              # Help menu
mem info       # Memory status  
wifi status    # Network info
m 1-6          # Manual mode control
```

## 🎮 Usage Guide

### Web Interface Control
The professional web interface provides:
- **Master BPM Control** (60-200 BPM with visual dial)
- **VJ Script Editor** with example performances
- **Manual Mode Override** with 6 mode buttons
- **Real-time Status** monitoring
- **Progress Tracking** during script execution

### VJ Script Examples

#### Basic Mode Switching
```javascript
bpm 120
rainbow 20beats        // Rainbow waves for 10 seconds
text('HELLO') 10beats  // Text display for 5 seconds
physics 16beats        // Physics ball for 8 seconds
```

#### Professional Performance Script
```javascript
// 'Digital Showcase' - 69 second performance
bpm 120

// Opening: Build energy with rainbow waves
rainbow 24beats

// Focus: Quick directional burst  
arrows 8beats

// Message: Custom text with sparkles
text('READY, FOR, THE, SHOW, ?') 30beats

// Dynamics: Physics demonstration
physics 20beats

// Connection: Eye contact moment
eye 40beats

// Finale: Energy explosion
rainbow 16beats
```

#### Advanced Sequences
```javascript
// Dynamic BPM changes
bpm 80
eye 20beats            // Slow, hypnotic start

bpm 140               // Increase energy
rainbow 12beats       // Fast rainbow burst

bpm 120               // Settle to performance tempo
text('DANCE, NOW') 16beats
physics 20beats
```

### Serial Commands (Development/Debug)
```bash
h                     # Show all commands
cycle off            # Disable auto-cycling

# Manual mode selection
m 1                  # Rainbow Waves
m 2                  # Arrow Flow  
m 3                  # Text Twinkle
m 4                  # Breakout Game
m 5                  # Eye Gaze
m 6                  # Physics Ball

# System monitoring
mem info             # Memory status
mem check            # Force memory check
wifi status          # WiFi connection info
ip                   # Show IP address
wifi scan            # Scan for networks

# Performance tuning
b 150                # Set brightness (0-255)
speed 20             # Frame delay (5-120ms)

# Network commands
ping                 # Test network connectivity
ota enable           # Enable OTA updates
ota disable          # Disable OTA updates
```

## 📊 System Specifications

### Performance Metrics
- **Flash Usage**: 70.5% (optimized with room for expansion)
- **RAM Usage**: 15.6% (efficient memory management)
- **Frame Rate**: 50+ FPS (smooth animations)
- **Response Time**: <100ms (web interface)
- **BPM Range**: 60-200 BPM (professional standard)

### Memory Management
- **Real-time Monitoring** with automatic alerts
- **Threshold Alerts** at 80% usage
- **Optimized String Parsing** to prevent fragmentation
- **Graceful Degradation** when memory is low
- **Serial Commands**: `mem info`, `mem check`

### WiFi & Connectivity
- **OTA Updates** for wireless programming
- **mDNS Support** for friendly hostnames
- **Cache-Busting** for reliable web interface updates
- **Auto-reconnection** with status monitoring
- **Dual Configuration** support with different hostnames

## 🏭 Production Installation Guide

### For Technical Users

#### Multi-Board Deployment
```bash
# 1. Program all boards via USB first
for board in matrix dualstrip; do
  echo "Programming $board board..."
  pio run --environment esp32dev-$board --target upload
  sleep 10  # Allow WiFi connection
done

# 2. Verify all boards online
ping esp32-lights.local && echo "Matrix board online"
ping esp32-lights-dual.local && echo "Dual strip board online"

# 3. Future updates via OTA only
pio run --target upload --environment esp32dev-ota  # Matrix
pio run --target upload --environment esp32dev-dualstrip-ota  # Dual strip
```

#### Network Planning
- **Reserve IP addresses** for static assignments (optional)
- **Document hostnames** for each installation location
- **Configure router** to prioritize IoT device traffic if needed
- **Plan WiFi coverage** for installation locations

### For Non-Technical Users

#### Option 1: Pre-Programmed Boards
1. **Request pre-programmed boards** with your WiFi credentials
2. **Power on** in final installation location
3. **Access web interface** at provided hostname
4. **Configure via web** for your specific needs

#### Option 2: Guided Technical Setup
1. **Install PlatformIO** following [official guide](https://platformio.org/install/cli)
2. **Download project** and edit WiFi credentials in `platformio.ini`
3. **Connect board via USB** and run upload command
4. **Test web interface** before final installation
5. **Install in final location** and verify connectivity

### Installation Validation Checklist

#### Hardware Validation
- [ ] **Power supply adequate** (calculate 60mA × LED count)
- [ ] **All LEDs light up** in test pattern
- [ ] **WiFi signal strong** at installation location
- [ ] **ESP32 board accessible** for future maintenance

#### Network Validation  
- [ ] **Board connects to WiFi** (check serial output)
- [ ] **Hostname resolves** (`ping esp32-lights.local`)
- [ ] **Web interface loads** in browser
- [ ] **OTA updates work** from development machine
- [ ] **Multiple devices** don't conflict on network

#### Performance Validation
- [ ] **All 6 modes work** correctly
- [ ] **VJ scripts execute** without errors
- [ ] **Memory usage stable** (<80% flash, <20% RAM)
- [ ] **No WiFi disconnections** during 24h test
- [ ] **Motion sensor responsive** (dual strip config)

### Common Installation Issues

#### "Board not found" on Upload
```bash
# Solution 1: Check USB connection
ls /dev/cu.* | grep -i usb

# Solution 2: Try different USB cable
# Solution 3: Install ESP32 drivers if needed
```

#### "Hostname not resolving"
```bash
# Solution 1: Use IP address instead
nmap -sn 192.168.1.0/24 | grep -B2 -A2 "esp32"

# Solution 2: Check mDNS on your system
# macOS/Linux: should work by default
# Windows: install Bonjour service
```

#### "OTA authentication failed"
```bash
# Solution: Check password in platformio.ini
# Default: "ledmatrix123"
# Must match on both sides
```

#### "Poor WiFi performance"
- **Move closer to router** during initial setup
- **Use 2.4GHz network** (not 5GHz)
- **Check for interference** from other devices
- **Consider WiFi extender** for distant installations

## 🎯 Usage Scenarios

### 🎵 Live VJ Performance
```
Setup: LED Matrix + Web Interface
Script: Dynamic performance with BPM changes
Control: Real-time web interface on tablet/phone
Duration: 30 seconds to 10+ minutes
```

### 🏠 Ambient Room Lighting  
```
Setup: Dual LED Strips + Motion Sensor
Mode: Auto-cycling through gentle modes
Trigger: Motion detection for brightness boost
Control: Web interface for manual override
```

### 🎮 Interactive Entertainment
```
Setup: LED Matrix + Breakout Mode
Mode: Interactive game with auto-reset
Control: Serial commands or web buttons
Usage: Parties, demonstrations, engagement
```

### 🎨 Art Installation
```
Setup: Any configuration
Script: Looping performance sequences
Control: Automated or scheduled via scripts
Duration: Continuous operation
```

### 📱 Smart Home Integration
```
Setup: Dual strips with motion sensor
Integration: WiFi + web API endpoints
Control: Home automation systems
Features: Motion-reactive lighting
```

## 🔧 Advanced Configuration

### Hardware Customization
```cpp
// In include/config.h - adjust for your setup
#define STRIP1_LENGTH 150    // Adjust LED count
#define STRIP2_LENGTH 150    // Second strip count
#define DEFAULT_BRIGHTNESS 70 // Startup brightness
#define DEFAULT_FRAME_DELAY 18 // Performance tuning
```

### Performance Tuning
```cpp
// Memory optimization
#define MEMORY_WARNING_THRESHOLD_PERCENT 80
#define MEMORY_CHECK_INTERVAL_MS 5000

// Animation parameters  
#define PHYSICS_DEFAULT_STEP_MS 20    // Physics framerate
#define DEFAULT_CYCLE_INTERVAL 10000  // Auto-mode timing
```

### Network Configuration
```ini
# platformio.ini - Advanced settings
build_flags = 
    -DWIFI_SSID="YourNetwork"
    -DWIFI_PASSWORD="YourPassword"
    -DOTA_HOSTNAME="esp32-lights"
    -DOTA_PASSWORD="your-ota-password"
```

## 📁 Project Architecture

```
esp32-lights/
├── src/                    # Core implementation
│   ├── main.cpp           # System initialization & main loop
│   ├── web_server.cpp     # VJ web interface & API
│   ├── memory_monitor.cpp # Real-time memory tracking
│   ├── display_modes.cpp  # Mode orchestration
│   ├── rainbow_mode.cpp   # Complex wave patterns
│   ├── text_mode.cpp      # Text display & twinkling
│   ├── physics_mode.cpp   # Bouncing ball simulation
│   ├── eye_mode.cpp       # Realistic eye simulation
│   ├── breakout_mode.cpp  # Interactive game
│   ├── arrow_mode.cpp     # Directional animations
│   ├── multi_strip.cpp    # Hardware abstraction
│   ├── led_matrix.cpp     # Matrix-specific functions
│   ├── serial_commands.cpp # Debug & development interface
│   └── wifi_manager.cpp   # Network & OTA management
├── include/               # Header files & configuration
├── plans/                 # Documentation & analysis
└── platformio.ini        # Build configuration
```

## 🔍 Known Limitations & Current Gaps

### Performance Limitations
- **Flash Usage**: At 70.5% - limited room for major new features
- **Single-threaded**: No parallel processing of animations
- **2.4GHz WiFi Only**: ESP32 limitation for connectivity
- **No Audio Input**: Missing music-reactive capabilities

### LED Strip Gaps
- **Limited Strip Patterns**: Fewer advanced animations compared to matrix
- **No Advanced Games**: Physics mode exists but could be enhanced
- **Basic Color Patterns**: Could benefit from more sophisticated algorithms

### Interface Limitations  
- **Web Only**: No native mobile app or MIDI controller support
- **Basic Error Handling**: Limited user feedback for failures
- **No Preset Management**: Cannot save/load custom VJ sequences
- **Limited Customization**: Few runtime-adjustable parameters

### Integration Gaps
- **No DMX Support**: Missing professional lighting protocol
- **No OSC Integration**: Missing Open Sound Control for pro audio
- **Limited Sensor Input**: Only basic motion detection
- **No Time-based Scheduling**: Cannot run automated daily shows

## 🚀 Recommended Next Steps

### High Priority Enhancements
1. **Advanced LED Strip Patterns** - Port more sophisticated animations
2. **Preset Management System** - Save/load custom VJ sequences  
3. **Mobile App Interface** - Native mobile control application
4. **Audio Integration** - Microphone input for music-reactive visuals

### Medium Priority Features
5. **DMX512 Protocol Support** - Professional lighting integration
6. **Advanced Error Handling** - Better user feedback and recovery
7. **Performance Optimization** - Multi-threading and frame rate guarantees
8. **Smart Home Integration** - Home Assistant, Alexa, Google compatibility

### Low Priority Additions
9. **MIDI Controller Support** - Professional DJ equipment integration
10. **Advanced Physics Games** - More interactive entertainment modes
11. **Environmental Sensors** - Temperature, humidity reactive visuals
12. **Time-based Automation** - Scheduled shows and daily patterns

## 📝 License

Open source project - feel free to modify, enhance, and share!

---

**Professional VJ System - Ready for Live Performance** 🎵✨

*Transform any space with synchronized LED visuals*