# 🌈 ESP32 LED Display Controller & VJ System

A comprehensive ESP32 LED controller with VJ (Video Jockey) capabilities, supporting multiple hardware configurations, WiFi connectivity, and professional beat-synchronized visual performances.

![ESP32 LED Matrix](https://img.shields.io/badge/ESP32-LED%20Display-blue?style=for-the-badge&logo=espressif)
![PlatformIO](https://img.shields.io/badge/PlatformIO-Compatible-orange?style=for-the-badge&logo=platformio)
![WiFi OTA](https://img.shields.io/badge/WiFi-OTA%20Updates-green?style=for-the-badge&logo=wifi)
![VJ Ready](https://img.shields.io/badge/VJ-Ready-purple?style=for-the-badge&logo=music)

## ✨ What This Does

Transform your ESP32 into a professional VJ system and mesmerizing LED display with multiple capabilities:

### 🎵 VJ Scripting Engine
- **Beat-Synchronized Visuals** - BPM-controlled animations for live performances
- **Dynamic Text Sequences** - Word-by-word text display with timing control
- **Real-time Script Execution** - Live VJ scripting with progress tracking
- **Professional Web Interface** - Simplified controls for live performance

### 👁️ Realistic Eye Mode
- **Natural Eye Movement** - Realistic pupil tracking and physical eye movement
- **Organic Blinking** - Natural blink patterns and timing
- **Authentic Colors** - White eyeball with natural iris colors (blue, green, brown, hazel)
- **Bigger Eye Display** - Enhanced size for better visibility

### 📝 Advanced Text Display
- **5x7 Pixel Font** - Crisp text rendering
- **Dynamic Sequences** - Custom word sequences with beat timing
- **Custom Text Support** - User-defined text sequences via VJ scripts

### 🎮 Interactive Modes
- **Breakout Game** - Interactive brick-breaking game
- **Rainbow Flow** - Flowing rainbow waves
- **Inward Arrows** - Color-changing arrows pointing to center

All controllable wirelessly via WiFi with professional OTA (Over-The-Air) updates!

## 🎛️ Hardware Configurations

This project supports multiple hardware setups with automatic configuration:

### Configuration 1: 32x16 LED Matrix (Original)
- **ESP32 Dev Board** + **32x16 LED Matrix** (two 16x16 WS2812B panels)
- **Pin**: GPIO 14 for LED data
- **Hostname**: `esp32-lights.local`
- **Use Case**: Wall-mounted display, room lighting

### Configuration 2: Dual LED Strips + Motion Sensor (New)
- **ESP32 Dev Board** + **Two LED Strips** + **PIR Motion Sensor**
- **Strip 1**: GPIO 14 (150 LEDs)
- **Strip 2**: GPIO 13 (150 LEDs)  
- **Motion**: GPIO 27 (PIR sensor)
- **Hostname**: `esp32-lights-dual.local`
- **Use Case**: Interactive room lighting, under-cabinet lights

### Configuration 3: Mixed Setup (Future)
- **32x16 Matrix** + **Additional Strip** + **Motion Sensor**
- **Best of both worlds**: Matrix display + extra lighting

## 🚀 Quick Start

### 1. Configure Your WiFi
Edit your network credentials in `platformio.ini`:
```ini
build_flags = 
    -DWIFI_SSID="YourNetworkName"
    -DWIFI_PASSWORD="YourPassword"
```

### 2. Choose Your Hardware Configuration

#### For 32x16 LED Matrix (Original)
```bash
# First USB upload
pio run --environment esp32dev --target upload

# Future wireless uploads
pio run --environment esp32dev-ota --target upload

# Access web interface
open http://esp32-lights.local/
```

#### For Dual LED Strips + Motion Sensor (New Board)
```bash
# First USB upload  
pio run --environment esp32dev-dualstrip --target upload

# Future wireless uploads (after adding OTA environment)
pio run --environment esp32dev-dualstrip-ota --target upload

# Access web interface
open http://esp32-lights-dual.local/
```

### 3. Monitor Your Device
```bash
# Watch the magic happen
pio device monitor
```

## 🎮 How to Control

### 🎵 VJ Mode (Primary Control Method)
Access the web interface at `http://esp32-lights.local/` for live VJ control:

#### VJ Script Examples:
```javascript
// Basic eye mode with movement
eye 8beats

// Custom text sequence with timing
text('HELLO, WORLD, READY, TO, DANCE, ?') 30beats

// Rainbow flow with beat sync
rainbow 16beats

// Breakout game session
breakout 60beats
```

#### BPM Control:
- **Live BPM Adjustment** - Real-time tempo control via web slider
- **Beat Synchronization** - All animations sync to current BPM
- **Professional Interface** - Simplified layout for live performance

### 📝 Text Mode Features
- **Dynamic Word Sequences** - Each word displays for calculated duration based on BPM
- **Custom Sequences** - Define your own text via VJ scripts
- **Beat-Perfect Timing** - Automatic timing calculation for smooth transitions
- **Question Mark Pauses** - Natural breaks in text flow

### 👁️ Eye Mode Features
- **Realistic Movement** - Natural pupil tracking and eye movement
- **Organic Blinking** - Variable blink intervals (2-6 seconds)
- **Natural Colors** - Authentic eye colors with white sclera
- **Enhanced Size** - Bigger eyes for better visibility

### Quick Mode Switching (Serial)
Connect to serial monitor for development/debugging:
- `m 1` → Rainbow flow 🌈
- `m 2` → Inward arrows ➡️
- `m 3` → Text display 📝  
- `m 4` → Breakout game 🎮
- `m 5` → Eye mode 👁️
- `h` → Show all commands

### WiFi & OTA Commands  
- `wifi status` → Check connection & signal
- `ota status` → Verify wireless updates ready
- `ip` → Show current IP address

### Fine-Tuning Display
- `b 100` → Set brightness (0-255)
- `speed 20` → Adjust animation speed
- `rot p1 90` → Rotate left panel 90°
- `flip left` → Flip right panel orientation

## 🏗️ Project Structure (Clean & Modular!)

```
esp32-lights/
├── src/
│   ├── main.cpp              # 🎯 Main program (clean 90 lines)
│   ├── wifi_manager.cpp      # 📶 WiFi & OTA handling  
│   ├── display_modes.cpp     # 🎨 All 5 animation modes
│   ├── led_matrix.cpp        # 💡 LED control & mapping
│   ├── font.cpp              # 🔤 5x7 pixel font system
│   ├── text_mode.cpp         # 📝 Dynamic text sequences
│   ├── eye_mode.cpp          # 👁️ Realistic eye simulation
│   ├── web_server.cpp        # 🌐 VJ interface & scripting
│   └── serial_commands.cpp   # ⌨️  Serial interface
├── include/
│   ├── config.h              # ⚙️  All configuration constants
│   └── *.h                   # 📄 Header files for each module
├── platformio.ini            # 🔧 Build config & WiFi credentials
└── README.md                 # 📖 This file!
```

## 🔧 Advanced Configuration

### LED Matrix Setup
```cpp
// in include/config.h
#define PIN_DATA 14        // GPIO pin for LED data
#define PANEL_W  16        // Individual panel width
#define PANEL_H  16        // Individual panel height  
#define PANELS_X 2         // Panels horizontally (side-by-side)
#define PANELS_Y 1         // Panels vertically
```

### WiFi & OTA Settings
```ini
# in platformio.ini
build_flags = 
    -DWIFI_SSID="YourNetwork"
    -DWIFI_PASSWORD="YourPassword"  
    -DOTA_HOSTNAME="esp32-lights"     # Access via esp32-lights.local
    -DOTA_PASSWORD="ledmatrix123"     # OTA security password
```

## 🎨 Display Modes Explained

### 🌈 Mode 1: Rainbow Flow
Flowing rainbow colors with diagonal movement patterns. The colors continuously shift and flow across the display creating a mesmerizing wave effect. Perfect for ambient lighting and VJ backgrounds.

### ➡️ Mode 2: Inward Arrows  
Two animated arrows pointing toward the center from left and right sides. Colors cycle through the rainbow spectrum while the arrows maintain their pointing animation. Great for directional visuals.

### 📝 Mode 3: Dynamic Text Display
Advanced text rendering system with multiple capabilities:
- **Static Text**: Shows "HELLO" in crisp 5x7 pixel font, perfectly centered
- **Dynamic Sequences**: Custom word-by-word display with beat synchronization
- **VJ Integration**: Script-controlled text sequences with timing
- **Professional Typography**: Clean, readable 5x7 font system

### 🎮 Mode 4: Breakout Game
Classic brick-breaking game! Colorful bricks fill the top portion while a ball bounces around. The game automatically resets when you switch to this mode. Interactive entertainment mode.

### 👁️ Mode 5: Realistic Eye Mode
Life-like eye simulation with advanced features:
- **Natural Pupil Movement**: Smooth tracking and realistic motion
- **Physical Eye Movement**: Entire eye moves left-right for realism
- **Organic Blinking**: Variable timing (2-6 seconds) with natural patterns
- **Authentic Colors**: White sclera with natural iris colors (blue, green, brown, hazel)
- **Enhanced Size**: Bigger eyes for better visibility and impact
- **Smooth Animation**: 60fps movement with physics-based motion

## 🚨 Troubleshooting

### WiFi Not Connecting?
1. ✅ Check network name/password in `platformio.ini`
2. ✅ Ensure 2.4GHz network (ESP32 doesn't support 5GHz)  
3. ✅ Type `wifi status` to check signal strength
4. ✅ Try `wifi connect` to manually reconnect

### OTA Upload Failing?
1. ✅ Verify WiFi connection first: `wifi status`
2. ✅ Check OTA is enabled: `ota status`  
3. ✅ Try IP address instead: `pio run --environment esp32dev-ota --target upload --upload-port 192.168.x.x`
4. ✅ Ensure firewall allows connections

### LEDs Not Working?
1. ✅ Check GPIO 14 connection to LED data pin
2. ✅ Verify 5V power supply capacity  
3. ✅ Test with `b 50` to reduce brightness
4. ✅ Try panel rotation: `rot p1 0` or `rot p2 180`

## 🔄 Development Workflow

```bash
# Make code changes
# ...

# Quick wireless upload (after first USB upload)
pio run --environment esp32dev-ota --target upload

# Monitor output
pio device monitor

# That's it! No cables needed! 🎉
```

## 🎯 Current Capabilities Summary

### ✅ VJ System Features
- **Professional BPM Control** - Live tempo adjustment (40-200 BPM)
- **Script Execution Engine** - Real-time VJ script parsing and execution
- **Beat Synchronization** - All modes sync to current BPM
- **Web Interface** - Simplified controls for live performance
- **Progress Tracking** - Visual feedback on script execution

### ✅ Advanced Visual Modes
- **Realistic Eye Mode** - Life-like eye simulation with natural movement
- **Dynamic Text Sequences** - Custom word-by-word display
- **Rainbow Flow** - Ambient flowing colors
- **Interactive Breakout** - Classic game mode
- **Directional Arrows** - Pointing animations

### ✅ Technical Features
- **ESP32 Optimization** - 69.3% flash usage with room for expansion
- **Dual Hardware Support** - LED matrix and strip configurations
- **OTA Updates** - Wireless programming capability
- **Serial Commands** - Development and debugging interface
- **Modular Architecture** - Clean, maintainable codebase

## 🚀 Future Enhancement Ideas

### 🎵 Audio Integration
- Music-reactive modes with microphone input
- Audio spectrum analysis for visual effects
- MIDI controller integration for live performance

### 🌐 Connectivity & Control
- DMX512 protocol support for professional lighting
- OSC (Open Sound Control) integration
- Smartphone app with advanced controls
- Web-based VJ script editor with syntax highlighting

### 🎮 Interactive Features
- Motion sensor integration for gesture control
- Multiple game modes (Snake, Tetris, Pong)
- Social media integration for live audience interaction
- Real-time data visualization (weather, stocks, etc.)

### 🏠 Smart Home Integration
- Home Assistant compatibility
- Alexa/Google Assistant voice control
- Time-based automated shows
- Environmental sensor data display

## 📜 License

Open source project - feel free to modify, enhance, and share! 

---

**Made with ❤️ and lots of colorful LEDs**