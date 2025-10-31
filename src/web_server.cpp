#include "web_server.h"
#include "config.h"
#include "wifi_manager.h"
#include "display_modes.h"
#include "motion_sensor.h"
#include "multi_strip.h"
#include "rainbow_mode.h"
#include "breakout_mode.h"
#include "led_matrix.h"
#include <ESPAsyncWebServer.h>
#include <ArduinoJson.h>

// Web server instance
AsyncWebServer server(80);
bool webServerEnabled = false;

// New web interface controls
bool loopingMode = false;
uint16_t animationBPM = 120;

void setupWebServer() {
  if (!wifiConnected) {
    Serial.println(F("WiFi not connected. Cannot setup web server."));
    return;
  }

  // Root endpoint - Visual DJ interface
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {
    String html = R"HTML(<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>🎛️ LED Visual DJ</title>
    <style>
        * { margin: 0; padding: 0; box-sizing: border-box; }
        body { 
            font-family: 'Inter', -apple-system, BlinkMacSystemFont, sans-serif;
            background: radial-gradient(circle at 30% 70%, #1a1a2e 0%, #16213e 50%, #0f3460 100%);
            min-height: 100vh; color: white; overflow-x: hidden;
        }
        .dj-console { 
            max-width: 1200px; margin: 0 auto; padding: 20px;
            display: grid; grid-template-columns: 1fr 350px; gap: 30px;
            min-height: 100vh;
        }
        
        /* Main Control Area */
        .main-controls { display: flex; flex-direction: column; gap: 25px; }
        .dj-header { 
            text-align: center; padding: 30px; 
            background: linear-gradient(135deg, rgba(139, 69, 19, 0.3) 0%, rgba(255, 140, 0, 0.2) 100%);
            border-radius: 20px; border: 2px solid rgba(255, 140, 0, 0.3);
        }
        .dj-header h1 { 
            font-size: 3rem; font-weight: 800; 
            background: linear-gradient(45deg, #ff8c00, #ffd700, #ff6347);
            -webkit-background-clip: text; -webkit-text-fill-color: transparent;
            margin-bottom: 10px;
        }
        .dj-header p { opacity: 0.8; font-size: 1.1rem; }
        .board-info { margin-top: 15px; }
        .board-name { 
            background: linear-gradient(45deg, #ff6b6b, #4ecdc4); 
            padding: 8px 16px; border-radius: 20px; font-weight: 600;
            color: #fff; text-shadow: 1px 1px 2px rgba(0,0,0,0.5);
            box-shadow: 0 3px 10px rgba(0,0,0,0.3);
        }
        
        /* Pattern Deck */
        .pattern-deck { 
            background: linear-gradient(135deg, rgba(50, 50, 70, 0.8) 0%, rgba(30, 30, 50, 0.9) 100%);
            backdrop-filter: blur(15px); border-radius: 20px; padding: 30px;
            border: 2px solid rgba(100, 255, 218, 0.3); position: relative;
        }
        .pattern-deck::before {
            content: ''; position: absolute; top: -2px; left: -2px; right: -2px; bottom: -2px;
            background: linear-gradient(45deg, #64ffda, #1de9b6, #00bcd4);
            border-radius: 20px; z-index: -1; opacity: 0.1;
        }
        .deck-title { 
            font-size: 1.5rem; font-weight: 700; margin-bottom: 20px;
            color: #64ffda; text-transform: uppercase; letter-spacing: 2px;
        }
        .pattern-grid { 
            display: grid; grid-template-columns: repeat(2, 1fr); gap: 15px; margin-bottom: 30px;
        }
        .pattern-btn { 
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            border: none; color: white; padding: 20px; border-radius: 15px;
            font-size: 1.1rem; font-weight: 600; cursor: pointer;
            transition: all 0.3s ease; position: relative; overflow: hidden;
        }
        .pattern-btn:hover { 
            transform: translateY(-3px) scale(1.02); 
            box-shadow: 0 15px 30px rgba(102, 126, 234, 0.4);
        }
        .pattern-btn.active { 
            background: linear-gradient(135deg, #f093fb 0%, #f5576c 100%);
            box-shadow: 0 0 30px rgba(240, 147, 251, 0.6);
        }
        
        /* Visual Controls */
        .visual-controls { 
            background: linear-gradient(135deg, rgba(70, 30, 70, 0.8) 0%, rgba(50, 20, 50, 0.9) 100%);
            backdrop-filter: blur(15px); border-radius: 20px; padding: 30px;
            border: 2px solid rgba(255, 105, 180, 0.3);
        }
        .control-section { margin-bottom: 25px; }
        .control-label { 
            font-size: 1.2rem; font-weight: 600; margin-bottom: 15px;
            color: #ff69b4; text-transform: uppercase; letter-spacing: 1px;
        }
        .slider-container { position: relative; margin-bottom: 20px; }
        .visual-slider { 
            width: 100%; height: 12px; border-radius: 6px;
            background: linear-gradient(90deg, #ff6b6b, #feca57, #48dbfb, #ff9ff3);
            outline: none; -webkit-appearance: none; cursor: pointer;
        }
        .visual-slider::-webkit-slider-thumb { 
            appearance: none; width: 24px; height: 24px; border-radius: 50%;
            background: linear-gradient(45deg, #fff, #f0f0f0);
            border: 3px solid #333; cursor: pointer; box-shadow: 0 3px 10px rgba(0,0,0,0.3);
        }
        .slider-value { 
            position: absolute; right: 0; top: -25px; 
            background: rgba(0,0,0,0.7); padding: 3px 8px; border-radius: 5px;
            font-size: 0.9rem; font-weight: 600;
        }
        
        /* Checkbox styling */
        .checkbox-container {
            display: flex; align-items: center; gap: 10px; cursor: pointer;
            padding: 10px 15px; background: rgba(255,255,255,0.05); border-radius: 10px;
            transition: all 0.3s ease;
        }
        .checkbox-container:hover { background: rgba(255,255,255,0.1); }
        .checkbox-container input[type="checkbox"] { display: none; }
        .checkmark {
            font-size: 1.5rem; transition: all 0.3s ease;
            color: #666;
        }
        .checkbox-container input:checked + .checkmark {
            color: #ff69b4; transform: scale(1.2);
        }
        
        /* Side Panel */
        .side-panel { display: flex; flex-direction: column; gap: 20px; }
        .status-panel, .config-panel { 
            background: linear-gradient(135deg, rgba(40, 40, 60, 0.8) 0%, rgba(20, 20, 40, 0.9) 100%);
            backdrop-filter: blur(15px); border-radius: 15px; padding: 20px;
            border: 1px solid rgba(255, 255, 255, 0.1);
        }
        .panel-title { 
            font-size: 1.1rem; font-weight: 600; margin-bottom: 15px;
            color: #ffd700; text-transform: uppercase; letter-spacing: 1px;
        }
        .status-grid { display: grid; gap: 10px; }
        .status-item { 
            display: flex; justify-content: space-between; align-items: center;
            padding: 8px 12px; background: rgba(255,255,255,0.05); border-radius: 8px;
        }
        .status-label { font-size: 0.9rem; opacity: 0.8; }
        .status-value { font-weight: 600; color: #4ade80; }
        
        /* Configuration (Hidden by default) */
        .config-toggle { 
            background: linear-gradient(45deg, #4a5568, #2d3748); border: none; color: white;
            padding: 8px 16px; border-radius: 8px; font-size: 0.9rem; cursor: pointer;
            transition: all 0.3s ease; margin-bottom: 15px;
        }
        .config-content { display: none; }
        .config-content.show { display: block; }
        .config-grid { display: grid; gap: 10px; }
        .config-btn { 
            background: rgba(255,255,255,0.1); border: none; color: white;
            padding: 8px 12px; border-radius: 6px; font-size: 0.8rem; cursor: pointer;
            transition: all 0.3s ease;
        }
        .config-btn:hover { background: rgba(255,255,255,0.2); }
        
        /* Responsive */
        @media (max-width: 1024px) {
            .dj-console { grid-template-columns: 1fr; gap: 20px; }
            .pattern-grid { grid-template-columns: 1fr; }
        }
    </style>
</head>
<body>
    <div class="dj-console">
        <div class="main-controls">
            <div class="dj-header">
                <h1>🎛️ LED VISUAL DJ</h1>
                <p>Create • Mix • Visualize</p>
                <div class="board-info">
                    <span class="board-name" id="boardName">Loading...</span>
                </div>
            </div>

            <!-- Pattern Selection Deck -->
            <div class="pattern-deck">
                <div class="deck-title">🎨 Pattern Deck</div>
                <div class="pattern-grid">
                    <button class="pattern-btn" onclick="setMode(1)">
                        🌈<br>Rainbow Wave
                    </button>
                    <button class="pattern-btn" onclick="setMode(2)">
                        ➡️<br>Inward Arrows
                    </button>
                    <button class="pattern-btn" onclick="setMode(3)">
                        📝<br>Text Display
                    </button>
                    <button class="pattern-btn" onclick="setMode(4)">
                        🧱<br>Breakout Game
                    </button>
                    <button class="pattern-btn" onclick="setMode(5)">
                        👁️<br>Blinking Eye
                    </button>
                </div>
            </div>

            <!-- Visual Controls -->
            <div class="visual-controls">
                <div class="control-section">
                    <div class="control-label">🔆 Master Brightness</div>
                    <div class="slider-container">
                        <input type="range" id="brightness" class="visual-slider" min="5" max="255" value="70"
                               oninput="updateBrightness(this.value)">
                        <div class="slider-value" id="brightnessValue">70</div>
                    </div>
                </div>

                <div class="control-section">
                    <div class="control-label">🌈 Color Intensity</div>
                    <div class="slider-container">
                        <input type="range" id="rainbowSat" class="visual-slider" min="0" max="255" value="255"
                               oninput="updateRainbowSat(this.value)">
                        <div class="slider-value" id="rainbowSatValue">255</div>
                    </div>
                </div>

                <div class="control-section">
                    <div class="control-label">✨ Color Brightness</div>
                    <div class="slider-container">
                        <input type="range" id="rainbowVal" class="visual-slider" min="0" max="255" value="120"
                               oninput="updateRainbowVal(this.value)">
                        <div class="slider-value" id="rainbowValValue">120</div>
                    </div>
                </div>

                <div class="control-section">
                    <div class="control-label">🔄 Auto Pattern Cycle</div>
                    <div class="pattern-grid">
                        <button class="pattern-btn" onclick="toggleCycle(true)">🔛 Enable</button>
                        <button class="pattern-btn" onclick="toggleCycle(false)">🔲 Disable</button>
                    </div>
                </div>

                <div class="control-section">
                    <div class="control-label">🔁 Pattern Looping</div>
                    <label class="checkbox-container">
                        <input type="checkbox" id="loopingMode" onchange="toggleLooping(this.checked)">
                        <span class="checkmark">♪</span>
                        Loop Current Pattern
                    </label>
                </div>

                <div class="control-section">
                    <div class="control-label">🎵 Animation BPM</div>
                    <div class="slider-container">
                        <input type="range" id="bpmSlider" class="visual-slider" min="60" max="180" value="120"
                               oninput="updateBPM(this.value)">
                        <div class="slider-value" id="bpmValue">120 BPM</div>
                    </div>
                </div>
            </div>
        </div>

        <!-- Side Panel -->
        <div class="side-panel">
            <!-- Status Panel -->
            <div class="status-panel">
                <div class="panel-title">📊 Live Status</div>
                <div class="status-grid">
                    <div class="status-item">
                        <span class="status-label">Current Pattern</span>
                        <span class="status-value" id="currentMode">-</span>
                    </div>
                    <div class="status-item">
                        <span class="status-label">WiFi</span>
                        <span class="status-value" id="wifiStatus">-</span>
                    </div>
                    <div class="status-item">
                        <span class="status-label">Motion Sensor</span>
                        <span class="status-value" id="motionSensor">-</span>
                    </div>
                    <div class="status-item">
                        <span class="status-label">Auto Cycle</span>
                        <span class="status-value" id="autoCycle">-</span>
                    </div>
                </div>
            </div>

            <!-- Configuration Panel (Collapsible) -->
            <div class="config-panel">
                <div class="panel-title">⚙️ Configuration</div>
                <button class="config-toggle" onclick="toggleConfig()">
                    🔧 Show Advanced Settings
                </button>
                <div class="config-content" id="configContent">
                    <div class="config-grid">
                        <button class="config-btn" onclick="toggleDebug(true)">🐛 Enable Debug</button>
                        <button class="config-btn" onclick="toggleDebug(false)">❌ Disable Debug</button>
                        <button class="config-btn" onclick="toggleMotion(true)">👁️ Enable Motion</button>
                        <button class="config-btn" onclick="toggleMotion(false)">🚫 Disable Motion</button>
                        <button class="config-btn" onclick="resetBricks()">🎮 Reset Game</button>
                    </div>
                    <div class="status-grid" style="margin-top: 15px;">
                        <div class="status-item">
                            <span class="status-label">Debug Mode</span>
                            <span class="status-value" id="debugMode">-</span>
                        </div>
                        <div class="status-item">
                            <span class="status-label">Hardware</span>
                            <span class="status-value" id="hardwareType">-</span>
                        </div>
                    </div>
                </div>
            </div>
        </div>
    </div>

    <script>
        let currentModeNum = 1;

        // API helper function
        async function apiCall(url, method = 'GET') {
            try {
                const response = await fetch(url, { method });
                return await response.json();
            } catch (error) {
                console.error('API call failed:', error);
                return null;
            }
        }

        // Button animation helper
        function animateButton(button, success = true) {
            button.classList.add('loading');
            setTimeout(() => {
                button.classList.remove('loading');
                button.classList.add(success ? 'success' : 'error');
                setTimeout(() => {
                    button.classList.remove('success', 'error');
                }, 1000);
            }, 200);
        }

        // Mode control
        async function setMode(mode) {
            const button = event.target;
            animateButton(button);
            const result = await apiCall(`/mode/${mode}`, 'POST');
            if (result) {
                currentModeNum = mode;
                updateModeButtons();
                updateStatus();
            }
        }

        function updateModeButtons() {
            document.querySelectorAll('.pattern-btn').forEach((btn, index) => {
                btn.classList.toggle('active', index + 1 === currentModeNum);
            });
        }

        // Configuration panel toggle
        function toggleConfig() {
            const content = document.getElementById('configContent');
            const button = document.querySelector('.config-toggle');
            const isVisible = content.classList.contains('show');
            
            if (isVisible) {
                content.classList.remove('show');
                button.textContent = '🔧 Show Advanced Settings';
            } else {
                content.classList.add('show');
                button.textContent = '🔧 Hide Advanced Settings';
            }
        }

        // Brightness control
        async function updateBrightness(value) {
            document.getElementById('brightnessValue').textContent = value;
            await apiCall(`/brightness/${value}`, 'POST');
            updateStatus();
        }

        // Cycle control
        async function toggleCycle(enabled) {
            const button = event.target;
            animateButton(button);
            await apiCall(`/cycle/${enabled ? 'on' : 'off'}`, 'POST');
            updateStatus();
        }
        
        // New looping control
        async function toggleLooping(enabled) {
            await apiCall(`/looping/${enabled ? 'on' : 'off'}`, 'POST');
            updateStatus();
        }
        
        // BPM control
        async function updateBPM(value) {
            document.getElementById('bpmValue').textContent = value + ' BPM';
            await apiCall(`/bpm/${value}`, 'POST');
            updateStatus();
        }

        // Game control
        async function resetBricks() {
            const button = event.target;
            animateButton(button);
            await apiCall('/reset/bricks', 'POST');
        }

        // Rainbow controls
        async function updateRainbowSat(value) {
            document.getElementById('rainbowSatValue').textContent = value;
            await apiCall(`/rainbow/sat/${value}`, 'POST');
        }

        async function updateRainbowVal(value) {
            document.getElementById('rainbowValValue').textContent = value;
            await apiCall(`/rainbow/val/${value}`, 'POST');
        }

        // Debug mode controls
        async function toggleDebug(enable) {
            const endpoint = enable ? '/debug/on' : '/debug/off';
            const response = await apiCall(endpoint, 'POST');
            if (response && response.status === 'ok') {
                updateStatus(); // Refresh status display
            }
        }

        // Motion sensor controls
        async function toggleMotion(enable) {
            const endpoint = enable ? '/motion/enable' : '/motion/disable';
            const response = await apiCall(endpoint, 'POST');
            if (response && response.status === 'ok') {
                updateStatus(); // Refresh status display
            }
        }

        // Status updates
        async function updateStatus() {
            const status = await apiCall('/status');
            if (status) {
                currentModeNum = status.mode;
                updateModeButtons();
                
                const modeNames = ['', 'Rainbow Wave', 'Inward Arrows', 'Text Display', 'Breakout Game', 'Blinking Eye'];
                document.getElementById('currentMode').textContent = modeNames[status.mode] || 'Unknown';
                
                // Update board name
                if (status.board_name) {
                    document.getElementById('boardName').textContent = status.board_name;
                }
                document.getElementById('autoCycle').textContent = status.cycle ? 'Enabled' : 'Disabled';
                document.getElementById('wifiStatus').textContent = status.wifi_connected ? 'Connected' : 'Disconnected';
                document.getElementById('debugMode').textContent = status.debug_mode ? 'Enabled' : 'Disabled';
                
                // Motion sensor status with detection indicator
                if (status.motion) {
                    const motionText = status.motion.enabled ? 
                        (status.motion.detected ? 'Active ⚡' : 'Ready') : 
                        'Disabled';
                    document.getElementById('motionSensor').textContent = motionText;
                }
                
                // Hardware type display
                if (status.hardware) {
                    const hwType = status.hardware.type === 1 ? 'Matrix 32x16' : 
                                  status.hardware.type === 2 ? 'Dual Strip' : 
                                  status.hardware.type === 3 ? 'Mixed Mode' : 'Unknown';
                    document.getElementById('hardwareType').textContent = hwType;
                }
                
                // Update sliders without triggering events
                document.getElementById('brightness').value = status.brightness;
                document.getElementById('brightnessValue').textContent = status.brightness;
                
                if (status.rainbow) {
                    document.getElementById('rainbowSat').value = status.rainbow.sat;
                    document.getElementById('rainbowSatValue').textContent = status.rainbow.sat;
                    document.getElementById('rainbowVal').value = status.rainbow.val;
                    document.getElementById('rainbowValValue').textContent = status.rainbow.val;
                }
            }
        }

        // Initialize and start auto-refresh
        updateStatus();
        setInterval(updateStatus, 2000);
    </script>
</body>
</html>)HTML";
    request->send(200, "text/html", html);
  });

  // Status endpoint - JSON response
  server.on("/status", HTTP_GET, [](AsyncWebServerRequest *request) {
    extern bool autoCycle;
    JsonDocument doc;
    doc["mode"] = MODE;
    doc["wifi_connected"] = wifiConnected;
    doc["ota_enabled"] = otaEnabled;
    doc["web_server_enabled"] = webServerEnabled;
    doc["brightness"] = strip.getBrightness();
    doc["cycle"] = autoCycle;
    doc["debug_mode"] = debugMode;
    doc["rainbow"]["sat"] = rainbowSat;
    doc["looping"] = loopingMode;
    doc["bpm"] = animationBPM;
    doc["board_name"] = multiStrip.getHardwareType();
    doc["rainbow"]["val"] = rainbowVal;
    doc["rainbow"]["speed"] = rainbowSpeed;
    doc["rainbow"]["dir"] = rainbowDir;
    
    // Motion sensor info
    doc["motion"]["enabled"] = motionSensorEnabled;
    doc["motion"]["detected"] = isMotionDetected();
    doc["motion"]["time_since"] = getTimeSinceMotion();
    
    // Hardware configuration info
    doc["hardware"]["type"] = HARDWARE_TYPE;
    doc["hardware"]["matrix_mode"] = multiStrip.getIsMatrixMode();
    doc["hardware"]["strip1_length"] = STRIP1_LENGTH;
    #if STRIP2_ENABLED
    doc["hardware"]["strip2_length"] = STRIP2_LENGTH;
    doc["hardware"]["strip2_enabled"] = true;
    #else
    doc["hardware"]["strip2_enabled"] = false;
    #endif
    
    String response;
    serializeJson(doc, response);
    request->send(200, "application/json", response);
  });

  // Mode control endpoints
  server.on("/mode/1", HTTP_POST, [](AsyncWebServerRequest *request) {
    extern bool autoCycle;
    MODE = 1;
    autoCycle = false; // Disable auto-cycle when user manually selects mode
    Serial.println(F("Web: Mode 1 (rainbow)"));
    request->send(200, "application/json", "{\"status\":\"ok\",\"mode\":1}");
  });

  server.on("/mode/2", HTTP_POST, [](AsyncWebServerRequest *request) {
    extern bool autoCycle;
    MODE = 2;
    autoCycle = false; // Disable auto-cycle when user manually selects mode
    Serial.println(F("Web: Mode 2 (arrows)"));
    request->send(200, "application/json", "{\"status\":\"ok\",\"mode\":2}");
  });

  server.on("/mode/3", HTTP_POST, [](AsyncWebServerRequest *request) {
    extern bool autoCycle;
    MODE = 3;
    autoCycle = false; // Disable auto-cycle when user manually selects mode
    Serial.println(F("Web: Mode 3 (text)"));
    request->send(200, "application/json", "{\"status\":\"ok\",\"mode\":3}");
  });

  server.on("/mode/4", HTTP_POST, [](AsyncWebServerRequest *request) {
    extern bool autoCycle;
    MODE = 4;
    autoCycle = false; // Disable auto-cycle when user manually selects mode
    Serial.println(F("Web: Mode 4 (breakout)"));
    request->send(200, "application/json", "{\"status\":\"ok\",\"mode\":4}");
  });
  server.on("/mode/5", HTTP_POST, [](AsyncWebServerRequest *request) {
    extern bool autoCycle;
    MODE = 5;
    autoCycle = false; // Disable auto-cycle when user manually selects mode
    Serial.println(F("Web: Mode 5 (eye)"));
    request->send(200, "application/json", "{\"status\":\"ok\",\"mode\":5}");
  });

  // Brightness control
  server.on("^\\/brightness\\/([0-9]+)$", HTTP_POST, [](AsyncWebServerRequest *request) {
    String brightnessStr = request->pathArg(0);
    int brightness = constrain(brightnessStr.toInt(), 0, 255);
    strip.setBrightness((uint8_t)brightness);
    strip.show();
    Serial.print(F("Web: Brightness set to "));
    Serial.println(brightness);
    
    JsonDocument doc;
    doc["status"] = "ok";
    doc["brightness"] = brightness;
    String response;
    serializeJson(doc, response);
    request->send(200, "application/json", response);
  });

  // Cycle control
  server.on("/cycle/on", HTTP_POST, [](AsyncWebServerRequest *request) {
    extern bool autoCycle;
    autoCycle = true;
    Serial.println(F("Web: Auto cycle enabled"));
    request->send(200, "application/json", "{\"status\":\"ok\",\"cycle\":true}");
  });

  server.on("/cycle/off", HTTP_POST, [](AsyncWebServerRequest *request) {
    extern bool autoCycle;
    autoCycle = false;
    Serial.println(F("Web: Auto cycle disabled"));
    request->send(200, "application/json", "{\"status\":\"ok\",\"cycle\":false}");
  });

  // Looping control endpoints
  server.on("/looping/on", HTTP_POST, [](AsyncWebServerRequest *request) {
    loopingMode = true;
    Serial.println(F("Web: Looping mode enabled"));
    request->send(200, "application/json", "{\"status\":\"ok\",\"looping\":true}");
  });
  server.on("/looping/off", HTTP_POST, [](AsyncWebServerRequest *request) {
    loopingMode = false;
    Serial.println(F("Web: Looping mode disabled"));
    request->send(200, "application/json", "{\"status\":\"ok\",\"looping\":false}");
  });

  // BPM control endpoint
  server.on("^/bpm/(\\d+)$", HTTP_POST, [](AsyncWebServerRequest *request) {
    String bpmStr = request->pathArg(0);
    uint16_t bpm = bpmStr.toInt();
    if (bpm >= 60 && bpm <= 180) {
      animationBPM = bpm;
      Serial.print(F("Web: BPM set to "));
      Serial.println(bpm);
      request->send(200, "application/json", "{\"status\":\"ok\",\"bpm\":" + String(bpm) + "}");
    } else {
      request->send(400, "application/json", "{\"status\":\"error\",\"message\":\"BPM must be between 60-180\"}");
    }
  });

  // Reset bricks
  server.on("/reset/bricks", HTTP_POST, [](AsyncWebServerRequest *request) {
    resetBricks();
    Serial.println(F("Web: Bricks reset"));
    request->send(200, "application/json", "{\"status\":\"ok\",\"action\":\"bricks_reset\"}");
  });

  // Rainbow controls
  server.on("^\\/rainbow\\/sat\\/([0-9]+)$", HTTP_POST, [](AsyncWebServerRequest *request) {
    String satStr = request->pathArg(0);
    rainbowSat = (uint8_t)constrain(satStr.toInt(), 0, 255);
    Serial.print(F("Web: Rainbow saturation set to "));
    Serial.println(rainbowSat);
    
    JsonDocument doc;
    doc["status"] = "ok";
    doc["rainbow_sat"] = rainbowSat;
    String response;
    serializeJson(doc, response);
    request->send(200, "application/json", response);
  });

  server.on("^\\/rainbow\\/val\\/([0-9]+)$", HTTP_POST, [](AsyncWebServerRequest *request) {
    String valStr = request->pathArg(0);
    rainbowVal = (uint8_t)constrain(valStr.toInt(), 0, 255);
    Serial.print(F("Web: Rainbow value set to "));
    Serial.println(rainbowVal);
    
    JsonDocument doc;
    doc["status"] = "ok";
    doc["rainbow_val"] = rainbowVal;
    String response;
    serializeJson(doc, response);
    request->send(200, "application/json", response);
  });

  // Debug mode toggle endpoints
  server.on("/debug/on", HTTP_POST, [](AsyncWebServerRequest *request) {
    debugMode = true;
    Serial.println(F("Web: Debug mode enabled"));
    JsonDocument doc;
    doc["status"] = "ok";
    doc["debug_mode"] = true;
    String response;
    serializeJson(doc, response);
    request->send(200, "application/json", response);
  });

  server.on("/debug/off", HTTP_POST, [](AsyncWebServerRequest *request) {
    debugMode = false;
    Serial.println(F("Web: Debug mode disabled"));
    JsonDocument doc;
    doc["status"] = "ok";
    doc["debug_mode"] = false;
    String response;
    serializeJson(doc, response);
    request->send(200, "application/json", response);
  });

  // Motion sensor control endpoints
  server.on("/motion/enable", HTTP_POST, [](AsyncWebServerRequest *request) {
    enableMotionSensor(true);
    Serial.println(F("Web: Motion sensor enabled"));
    JsonDocument doc;
    doc["status"] = "ok";
    doc["motion_enabled"] = motionSensorEnabled;
    String response;
    serializeJson(doc, response);
    request->send(200, "application/json", response);
  });

  server.on("/motion/disable", HTTP_POST, [](AsyncWebServerRequest *request) {
    enableMotionSensor(false);
    Serial.println(F("Web: Motion sensor disabled"));
    JsonDocument doc;
    doc["status"] = "ok";
    doc["motion_enabled"] = motionSensorEnabled;
    String response;
    serializeJson(doc, response);
    request->send(200, "application/json", response);
  });

  // Simple API info endpoint
  server.on("/api", HTTP_GET, [](AsyncWebServerRequest *request) {
    String html = "<!DOCTYPE html><html><head><title>ESP32 LED Matrix API</title></head><body>";
    html += "<h1>🌈 ESP32 LED Matrix API</h1>";
    html += "<p>Current Mode: " + String(MODE) + "</p>";
    html += "<h2>API Endpoints:</h2>";
    html += "<ul>";
    html += "<li>GET /status - Get current status</li>";
    html += "<li>POST /mode/1 - Rainbow flow</li>";
    html += "<li>POST /mode/2 - Inward arrows</li>";
    html += "<li>POST /mode/3 - Text display</li>";
    html += "<li>POST /mode/4 - Breakout game</li>";
    html += "<li>POST /brightness/[0-255] - Set brightness</li>";
    html += "<li>POST /cycle/on - Enable auto cycling</li>";
    html += "<li>POST /cycle/off - Disable auto cycling</li>";
    html += "<li>POST /reset/bricks - Reset breakout bricks</li>";
    html += "<li>POST /rainbow/sat/[0-255] - Rainbow saturation</li>";
    html += "<li>POST /rainbow/val/[0-255] - Rainbow brightness</li>";
    html += "</ul>";
    html += "</body></html>";
    request->send(200, "text/html", html);
  });

  // 404 handler
  server.onNotFound([](AsyncWebServerRequest *request) {
    request->send(404, "application/json", "{\"error\":\"Not found\"}");
  });

  server.begin();
  webServerEnabled = true;
  Serial.println(F("Web server started on port 80"));
  Serial.print(F("Access at: http://"));
  Serial.print(WiFi.localIP());
  Serial.println(F("/"));
}

void handleWebServer() {
  // AsyncWebServer handles requests automatically
  // No explicit handling needed in loop
}

void stopWebServer() {
  if (webServerEnabled) {
    server.end();
    webServerEnabled = false;
    Serial.println(F("Web server stopped"));
  }
}