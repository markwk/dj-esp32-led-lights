# VJ Scripting System Design

## Overview
A live coding interface for ESP32 LED systems that allows real-time visual programming with BPM synchronization, parameter control, and sequence automation.

## Core Features

### 1. Scripting Language (Simple DSL)
```
// Basic syntax examples:
play rainbow(hue=120, speed=2) for 8 beats
play eye(color=blue, blink_rate=0.5) for 4 beats  
play breakout(ball_speed=3, paddle_color=red) for 16 beats
transition fade(duration=1beat)

// BPM and timing
set bpm 128
set loop_length 32 beats

// Parameters and variables
$primary_hue = 240
$accent_color = rgb(255,100,0)
play rainbow(hue=$primary_hue) for 4 beats

// Conditional and reactive
if motion_detected:
    play eye(color=white, brightness=255) for 2 beats
else:
    play rainbow(sat=128) for 4 beats

// Sequences
sequence intro:
    play rainbow(hue=0) for 8 beats
    play arrows(color=red) for 8 beats
    play text(message="PARTY", color=rainbow) for 8 beats

sequence drop:
    play eye(color=white, blink_rate=2) for 4 beats
    play breakout(speed=5) for 12 beats
```

### 2. Web Interface Components

#### Script Editor
- Monaco editor with syntax highlighting
- Live error checking and autocomplete
- Save/load scripts from ESP32 memory
- Real-time preview of script execution

#### BPM Control Panel
- **Tap Tempo**: Button to tap BPM manually
- **BPM Slider**: Fine-tune tempo (60-200 BPM)
- **Beat Counter**: Visual beat indicator with LED pulse
- **Sync Controls**: Start/Stop/Reset script execution
- **Loop Controls**: Loop entire script or sections

#### Live Parameter Controls
- **Sliders**: Real-time parameter adjustment during playback
- **Color Picker**: Live color changes
- **Trigger Buttons**: Instant mode switches or effects
- **Motion Override**: Manual motion simulation

### 3. Technical Architecture

#### Script Parser (`script_engine.h/.cpp`)
```cpp
struct ScriptCommand {
    String mode;              // "rainbow", "eye", "breakout"
    JsonDocument parameters;  // Mode-specific parameters
    uint32_t duration_beats;  // Duration in beats
    String transition;        // Optional transition effect
};

struct ScriptSequence {
    String name;
    std::vector<ScriptCommand> commands;
    bool loop;
};

class ScriptEngine {
    std::vector<ScriptSequence> sequences;
    uint32_t current_beat;
    uint16_t bpm;
    bool is_playing;
    
public:
    void parseScript(String script);
    void executeStep();
    void setBPM(uint16_t bpm);
    void startPlayback();
    void stopPlayback();
    void setParameter(String param, String value);
};
```

#### BPM Engine (`bpm_engine.h/.cpp`)
```cpp
class BPMEngine {
    uint16_t bpm;
    uint32_t last_beat_time;
    uint32_t beat_interval_ms;
    uint32_t beat_counter;
    
public:
    void setBPM(uint16_t bpm);
    void tapTempo();           // Calculate BPM from taps
    bool isBeatTime();         // Check if it's time for next beat
    uint32_t getBeatNumber();  // Current beat in sequence
    float getBeatProgress();   // 0.0-1.0 within current beat
};
```

#### Enhanced Mode Parameters
Update existing modes to accept parameters:
```cpp
// Rainbow mode parameters
struct RainbowParams {
    uint16_t hue = 0;
    uint8_t saturation = 255;
    uint8_t brightness = 120;
    float speed = 1.0;
    bool direction = true;
};

// Eye mode parameters  
struct EyeParams {
    uint32_t color = 0x0000FF;
    float blink_rate = 1.0;
    uint8_t brightness = 180;
    bool motion_reactive = true;
};

// Update function signatures
void drawRainbowMode(const RainbowParams* params = nullptr);
void drawEyeMode(const EyeParams* params = nullptr);
```

### 4. Web Interface Design

#### Layout
```
┌─────────────────┬─────────────────┐
│   Script Editor │  Live Controls  │
│                 │                 │
│ play rainbow(   │ ┌─BPM: 128────┐ │
│   hue=120,      │ │ [Tap Tempo] │ │
│   speed=2       │ │ ●●●○ Beat   │ │
│ ) for 8 beats   │ └─────────────┘ │
│                 │                 │
│ [Parse] [Play]  │ ┌─Parameters──┐ │
│ [Stop]  [Save]  │ │ Hue: ████   │ │
│                 │ │ Speed: ███  │ │
│                 │ │ Bright: ██  │ │
├─────────────────┼─────────────────┤
│   Pattern Deck  │  Script Library │
│ [Rainbow][Eye]  │ • Club_Mix.vj   │
│ [Arrows][Break] │ • Chill_Out.vj  │
│ [Script Mode]   │ • Custom_1.vj   │
└─────────────────┴─────────────────┘
```

#### Script Mode Button
Add "Script Mode" as Mode 6 that executes the currently loaded script.

### 5. Implementation Phases

#### Phase 1: BPM Engine Foundation
- Implement BPMEngine class with tap tempo
- Add beat synchronization to existing modes
- Create beat indicator in web interface

#### Phase 2: Parameter System
- Enhance existing modes to accept parameters
- Create parameter structures for each mode
- Add live parameter controls to web interface

#### Phase 3: Script Parser
- Implement basic script parsing
- Support simple commands: `play mode() for X beats`
- Add script editor to web interface

#### Phase 4: Advanced Features
- Add variables, conditionals, sequences
- Implement transition effects
- Add script library and save/load

### 6. Example Scripts

#### Basic Club Mix
```
set bpm 128
set loop_length 32

sequence verse:
    play rainbow(hue=240, speed=1) for 16 beats
    play arrows(color=blue) for 8 beats
    play eye(color=white, blink_rate=0.5) for 8 beats

sequence chorus:
    play breakout(speed=3, colors=rainbow) for 16 beats
    play rainbow(speed=4, hue=sweep) for 16 beats

play verse
play chorus
play verse  
play chorus
```

#### Motion-Reactive Performance
```
set bpm 120

if motion_detected:
    play eye(color=white, brightness=255, blink_rate=2) for 2 beats
    play rainbow(speed=5, hue=random) for 6 beats
else:
    play rainbow(hue=120, speed=0.5) for 8 beats
    
// Emergency override
on button_press:
    play breakout(speed=10) for 4 beats
```

### 7. Storage and Performance

#### Script Storage
- Use ESP32 SPIFFS to store scripts
- Limit: ~100KB for scripts (allows many sequences)
- JSON format for easy parsing

#### Performance Optimization
- Pre-parse scripts into command arrays
- Cache parameter objects to avoid allocations
- Use beat-based timing instead of millisecond precision

### 8. Future Extensions

- **MIDI Input**: Sync with external MIDI clock
- **Audio Analysis**: Beat detection from microphone
- **Multi-Board Sync**: Coordinate multiple ESP32s
- **Mobile App**: Dedicated VJ controller app
- **Cloud Scripts**: Share scripts online

This VJ scripting system would transform the ESP32 into a powerful live visual performance tool while maintaining simplicity for casual users.