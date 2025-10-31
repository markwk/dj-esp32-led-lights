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

void setupWebServer() {
  if (!wifiConnected) {
    Serial.println(F("WiFi not connected. Cannot setup web server."));
    return;
  }

  // Root endpoint - full web interface
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {
    String html = R"HTML(<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>🌈 ESP32 LED Matrix Controller</title>
    <style>
        * { margin: 0; padding: 0; box-sizing: border-box; }
        body { 
            font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', Roboto, sans-serif;
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            min-height: 100vh; color: white; padding: 20px;
        }
        .container { max-width: 800px; margin: 0 auto; }
        .header { text-align: center; margin-bottom: 40px; }
        .header h1 { font-size: 2.5rem; margin-bottom: 10px; }
        .status-card, .control-card { 
            background: rgba(255,255,255,0.1); backdrop-filter: blur(10px);
            border-radius: 15px; padding: 25px; margin-bottom: 25px;
            border: 1px solid rgba(255,255,255,0.2);
        }
        .status-grid { display: grid; grid-template-columns: repeat(auto-fit, minmax(200px, 1fr)); gap: 15px; }
        .status-item { text-align: center; padding: 15px; background: rgba(255,255,255,0.1); border-radius: 10px; }
        .status-value { font-size: 1.5rem; font-weight: bold; color: #4ade80; }
        .mode-buttons { display: grid; grid-template-columns: repeat(auto-fit, minmax(150px, 1fr)); gap: 15px; margin-bottom: 25px; }
        .btn { 
            background: linear-gradient(45deg, #4ade80, #22d3ee); border: none; color: white;
            padding: 15px 20px; border-radius: 10px; font-size: 1rem; font-weight: 600;
            cursor: pointer; transition: all 0.3s ease; position: relative; overflow: hidden;
        }
        .btn:hover { transform: translateY(-2px); box-shadow: 0 10px 20px rgba(0,0,0,0.2); }
        .btn:active { transform: translateY(0); }
        .btn.active { background: linear-gradient(45deg, #f59e0b, #ef4444); }
        .slider-group { margin-bottom: 20px; }
        .slider-group label { display: block; margin-bottom: 8px; font-weight: 600; }
        .slider { width: 100%; height: 8px; border-radius: 5px; background: rgba(255,255,255,0.3);
                 outline: none; -webkit-appearance: none; }
        .slider::-webkit-slider-thumb { 
            appearance: none; width: 20px; height: 20px; border-radius: 50%;
            background: #4ade80; cursor: pointer;
        }
        .control-row { display: flex; gap: 15px; align-items: center; margin-bottom: 15px; }
        .control-row label { min-width: 120px; font-weight: 600; }
        .btn-small { padding: 8px 16px; font-size: 0.9rem; }
        .rainbow-controls { display: grid; grid-template-columns: repeat(auto-fit, minmax(200px, 1fr)); gap: 15px; }
        .loading { opacity: 0.6; pointer-events: none; }
        .success { background: linear-gradient(45deg, #22c55e, #16a34a) !important; }
        .error { background: linear-gradient(45deg, #ef4444, #dc2626) !important; }
    </style>
</head>
<body>
    <div class="container">
        <div class="header">
            <h1>🌈 ESP32 LED Matrix</h1>
            <p>Real-time LED Pattern Controller</p>
        </div>

        <div class="status-card">
            <h2>📊 System Status</h2>
            <div class="status-grid">
                <div class="status-item">
                    <div>Current Mode</div>
                    <div class="status-value" id="currentMode">-</div>
                </div>
                <div class="status-item">
                    <div>Brightness</div>
                    <div class="status-value" id="currentBrightness">-</div>
                </div>
                <div class="status-item">
                    <div>Auto Cycle</div>
                    <div class="status-value" id="autoCycle">-</div>
                </div>
                <div class="status-item">
                    <div>WiFi</div>
                    <div class="status-value" id="wifiStatus">-</div>
                </div>
                <div class="status-item">
                    <div>Debug Mode</div>
                    <div class="status-value" id="debugMode">-</div>
                </div>
                <div class="status-item">
                    <div>Motion Sensor</div>
                    <div class="status-value" id="motionSensor">-</div>
                </div>
            </div>
        </div>

        <div class="control-card">
            <h2>🎨 Display Modes</h2>
            <div class="mode-buttons">
                <button class="btn" onclick="setMode(1)">🌈 Rainbow Flow</button>
                <button class="btn" onclick="setMode(2)">➡️ Inward Arrows</button>
                <button class="btn" onclick="setMode(3)">📝 Text Display</button>
                <button class="btn" onclick="setMode(4)">🎮 Breakout Game</button>
            </div>
        </div>

        <div class="control-card">
            <h2>⚙️ Controls</h2>
            
            <div class="slider-group">
                <label for="brightness">💡 Brightness: <span id="brightnessValue">128</span></label>
                <input type="range" id="brightness" class="slider" min="0" max="255" value="128" 
                       oninput="updateBrightness(this.value)">
            </div>

            <div class="control-row">
                <label>🔄 Auto Cycle:</label>
                <button class="btn btn-small" onclick="setCycle(true)">Enable</button>
                <button class="btn btn-small" onclick="setCycle(false)">Disable</button>
            </div>

            <div class="control-row">
                <label>🎮 Game Reset:</label>
                <button class="btn btn-small" onclick="resetBricks()">Reset Bricks</button>
            </div>
        </div>

        <div class="control-card">
            <h2>🔧 Debug & Sensor Controls</h2>
            <div class="mode-buttons">
                <button class="btn" onclick="toggleDebug(true)">🐛 Enable Debug</button>
                <button class="btn" onclick="toggleDebug(false)">🐛 Disable Debug</button>
                <button class="btn" onclick="toggleMotion(true)">👁️ Enable Motion</button>
                <button class="btn" onclick="toggleMotion(false)">👁️ Disable Motion</button>
            </div>
        </div>

        <div class="control-card">
            <h2>🌈 Rainbow Settings</h2>
            <div class="rainbow-controls">
                <div class="slider-group">
                    <label for="rainbowSat">Saturation: <span id="rainbowSatValue">255</span></label>
                    <input type="range" id="rainbowSat" class="slider" min="0" max="255" value="255"
                           oninput="updateRainbowSat(this.value)">
                </div>
                <div class="slider-group">
                    <label for="rainbowVal">Brightness: <span id="rainbowValValue">120</span></label>
                    <input type="range" id="rainbowVal" class="slider" min="0" max="255" value="120"
                           oninput="updateRainbowVal(this.value)">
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
            document.querySelectorAll('.mode-buttons .btn').forEach((btn, index) => {
                btn.classList.toggle('active', index + 1 === currentModeNum);
            });
        }

        // Brightness control
        async function updateBrightness(value) {
            document.getElementById('brightnessValue').textContent = value;
            await apiCall(`/brightness/${value}`, 'POST');
            updateStatus();
        }

        // Cycle control
        async function setCycle(enabled) {
            const button = event.target;
            animateButton(button);
            await apiCall(`/cycle/${enabled ? 'on' : 'off'}`, 'POST');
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
                
                const modeNames = ['', 'Rainbow Flow', 'Inward Arrows', 'Text Display', 'Breakout Game'];
                document.getElementById('currentMode').textContent = modeNames[status.mode] || 'Unknown';
                document.getElementById('currentBrightness').textContent = status.brightness;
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
    MODE = 1;
    Serial.println(F("Web: Mode 1 (rainbow)"));
    request->send(200, "application/json", "{\"status\":\"ok\",\"mode\":1}");
  });

  server.on("/mode/2", HTTP_POST, [](AsyncWebServerRequest *request) {
    MODE = 2;
    Serial.println(F("Web: Mode 2 (arrows)"));
    request->send(200, "application/json", "{\"status\":\"ok\",\"mode\":2}");
  });

  server.on("/mode/3", HTTP_POST, [](AsyncWebServerRequest *request) {
    MODE = 3;
    Serial.println(F("Web: Mode 3 (text)"));
    request->send(200, "application/json", "{\"status\":\"ok\",\"mode\":3}");
  });

  server.on("/mode/4", HTTP_POST, [](AsyncWebServerRequest *request) {
    MODE = 4;
    Serial.println(F("Web: Mode 4 (breakout)"));
    request->send(200, "application/json", "{\"status\":\"ok\",\"mode\":4}");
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