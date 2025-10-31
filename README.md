# 🌈 ESP32 LED Display Controller

A modular ESP32 LED controller supporting multiple hardware configurations with WiFi connectivity and wireless programming capabilities.

![ESP32 LED Matrix](https://img.shields.io/badge/ESP32-LED%20Display-blue?style=for-the-badge&logo=espressif)
![PlatformIO](https://img.shields.io/badge/PlatformIO-Compatible-orange?style=for-the-badge&logo=platformio)
![WiFi OTA](https://img.shields.io/badge/WiFi-OTA%20Updates-green?style=for-the-badge&logo=wifi)

## ✨ What This Does

Transform your ESP32 into a mesmerizing LED display that cycles through beautiful animated patterns:
- 🌈 **Rainbow Flow** - Flowing rainbow waves
- ➡️ **Inward Arrows** - Color-changing arrows pointing to center  
- 📝 **Hello Text** - Crisp 5x7 pixel font display
- 🎮 **Breakout Game** - Interactive brick-breaking game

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

### Quick Mode Switching
Connect to serial monitor and type:
- `m 1` → Rainbow flow 🌈
- `m 2` → Inward arrows ➡️
- `m 3` → Text display 📝  
- `m 4` → Breakout game 🎮
- `h` → Show all commands

### Auto Mode Cycling
By default, modes automatically cycle every 10 seconds. Control with:
- `cycle off` → Stop auto-cycling
- `cycle on` → Resume auto-cycling  
- `cycle 5000` → Change to 5-second intervals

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
│   ├── display_modes.cpp     # 🎨 All 4 animation modes
│   ├── led_matrix.cpp        # 💡 LED control & mapping
│   ├── font.cpp              # 🔤 5x7 pixel font system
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
Flowing rainbow colors with diagonal movement patterns. The colors continuously shift and flow across the display creating a mesmerizing wave effect.

### ➡️ Mode 2: Inward Arrows  
Two animated arrows pointing toward the center from left and right sides. Colors cycle through the rainbow spectrum while the arrows maintain their pointing animation.

### 📝 Mode 3: Text Display
Shows "HELLO" in crisp 5x7 pixel font, perfectly centered on the display. Uses cyan color for high visibility and clean appearance.

### 🎮 Mode 4: Breakout Game
Classic brick-breaking game! Colorful bricks fill the top portion while a ball bounces around. The game automatically resets when you switch to this mode.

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

## 🎯 Next Steps & Ideas

- 🎵 Add music-reactive modes
- 🌡️ Display sensor data (temperature, time, etc.)
- 🎮 Add interactive games via web interface
- 📱 Create smartphone app control
- 🏠 Integrate with home automation systems

## 📜 License

Open source project - feel free to modify, enhance, and share! 

---

**Made with ❤️ and lots of colorful LEDs**