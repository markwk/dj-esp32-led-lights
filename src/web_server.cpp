#include "web_server.h"
#include "config.h"
#include "memory_monitor.h"
#include "wifi_manager.h"
#include "display_modes.h"
#include "motion_sensor.h"
#include "multi_strip.h"
#include "rainbow_mode.h"
#include "breakout_mode.h"
#include "led_matrix.h"
#include "text_mode.h"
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

  // Root endpoint - Simplified VJ interface (v2.0 - updated modes)
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {
    String html = R"HTML(<!DOCTYPE html>
<html>
<head>
    <meta charset="UTF-8">
    <meta http-equiv="Cache-Control" content="no-cache, no-store, must-revalidate">
    <meta http-equiv="Pragma" content="no-cache">
    <meta http-equiv="Expires" content="0">
    <title>LED VJ Control v2.0 - 6 Modes</title>
    <style>
        body { font-family: Arial; background: #1a1a2e; color: white; padding: 20px; }
        .section { background: #2d3748; padding: 20px; margin: 10px 0; border-radius: 10px; }
        .bpm-dial { width: 80px; height: 80px; background: #4a5568; border-radius: 50%; 
                    display: flex; align-items: center; justify-content: center; margin: 10px auto; }
        textarea { width: 100%; height: 100px; background: #2d3748; color: white; border: 1px solid #4a5568; }
        button { background: #4299e1; color: white; border: none; padding: 10px 20px; 
                 margin: 5px; border-radius: 5px; cursor: pointer; }
        .pattern-btn { background: #667eea; }
        .primary { background: #8a2be2; }
    </style>
</head>
<body>
    <h1>🎛️ LED VJ Control v2.0</h1>
    <div id="boardName">Loading...</div>
    
    <!-- BPM Control -->
    <div class="section">
        <h3>🎵 Master BPM Control</h3>
        <div class="bpm-dial" id="bpmDial">
            <span id="bpmDisplay">120</span>
        </div>
        <div style="margin: 15px 0;">
            <div style="display: flex; justify-content: space-between; margin-bottom: 5px; font-size: 0.9rem;">
                <span>Slow (60)</span>
                <span>Medium (120)</span>
                <span>Fast (200)</span>
            </div>
            <input type="range" id="bpmSlider" min="60" max="200" value="120" 
                   oninput="updateBPM(this.value)" style="width: 100%; height: 20px;">
        </div>
        <div style="text-align: center;">Beat: <span id="beatCounter">1</span> | BPM: <span id="bpmValue">120</span></div>
    </div>
    
    <!-- Script Control -->
    <div class="section">
        <h3>🎬 VJ Script</h3>
        <textarea id="scriptInput">// VJ Performance: 'Digital Showcase'
bpm 120

// Opening: Dramatic Rainbow Waves (12 sec)
rainbow 24beats

// Focus: Quick Arrow Burst (4 sec)  
arrows 8beats

// Message: Custom Text Display (15 sec)
text('HELLO, WORLD, READY, FOR, THE, SHOW, ?') 30beats

// Interaction: Physics Ball Demo (10 sec)
physics 20beats

// Mesmerize: Eye Contact (20 sec)
eye 40beats

// Finale: Rainbow Energy (8 sec)
rainbow 16beats

// Total: ~69 seconds of visual storytelling</textarea>
        <div>
            <button class="primary" onclick="runScript()">▶️ RUN</button>
            <button onclick="stopScript()">⏹️ STOP</button>
            <button onclick="pauseScript()">⏸️ PAUSE</button>
        </div>
        <div>Status: <span id="scriptStatus">Ready</span></div>
        <div>Line: <span id="scriptLine">-</span> Beat: <span id="scriptBeat">0/0</span></div>
    </div>
    
    <!-- Manual Override -->
    <div class="section">
        <h3>🎨 Manual Override</h3>
        <button class="pattern-btn" onclick="manualMode(1)">🌈 Rainbow Waves</button>
        <button class="pattern-btn" onclick="manualMode(2)">➡️ Arrow Flow</button>
        <button class="pattern-btn" onclick="manualMode(3)">✨ Text Twinkle</button>
        <button class="pattern-btn" onclick="manualMode(4)">🧱 Breakout Game</button>
        <button class="pattern-btn" onclick="manualMode(5)">👁️ Eye Gaze</button>
        <button class="pattern-btn" onclick="manualMode(6)">⚽ Physics Ball</button>
    </div>
    
    <!-- Status -->
    <div class="section">
        <h3>📊 Status</h3>
        <div>Pattern: <span id="currentMode">-</span></div>
        <div>WiFi: <span id="wifiStatus">-</span></div>
        <div>Mode: <span id="scriptMode">Manual</span></div>
    </div>

    <script>
        let currentBPM = 120;
        let scriptRunning = false;
        let scriptPaused = false;
        let currentScriptLine = 0;
        let scriptLines = [];
        let beatCounter = 1;
        let beatInterval;
        
        async function apiCall(url, method = 'GET', data = null) {
            try {
                const options = { method };
                if (data && method === 'POST') {
                    options.body = new URLSearchParams(data);
                    options.headers = { 'Content-Type': 'application/x-www-form-urlencoded' };
                }
                const response = await fetch(url, options);
                return await response.json();
            } catch (error) {
                console.error('API call failed:', error);
                return null;
            }
        }
        
        async function updateBPM(value) {
            currentBPM = parseInt(value);
            document.getElementById('bpmDisplay').textContent = currentBPM;
            document.getElementById('bpmValue').textContent = currentBPM;
            await apiCall('/bpm', 'POST', { value: currentBPM });
            
            // Update beat counter interval
            clearInterval(beatInterval);
            startBeatCounter();
        }
        
        function startBeatCounter() {
            const beatTime = (60 / currentBPM) * 1000;
            beatInterval = setInterval(() => {
                beatCounter = (beatCounter % 8) + 1;
                document.getElementById('beatCounter').textContent = beatCounter;
            }, beatTime);
        }
        
        async function runScript() {
            const script = document.getElementById('scriptInput').value.trim();
            if (!script) return;
            
            scriptRunning = true;
            document.getElementById('scriptStatus').textContent = 'Running';
            document.getElementById('scriptMode').textContent = 'Script Active';
            
            scriptLines = script.split('\n').filter(line => line.trim());
            
            for (let i = 0; i < scriptLines.length && scriptRunning; i++) {
                currentScriptLine = i + 1;
                document.getElementById('scriptLine').textContent = currentScriptLine + '/' + scriptLines.length;
                
                const line = scriptLines[i].trim().toLowerCase();
                
                if (line.startsWith('bpm ')) {
                    const bpm = parseInt(line.split(' ')[1]);
                    if (bpm >= 60 && bpm <= 200) {
                        await updateBPM(bpm);
                    }
                } else if (line.includes('beats')) {
                    const parts = line.split(' ');
                    const command = parts[0];
                    const beatsPart = parts.find(part => part.includes('beats'));
                    const beats = parseInt(beatsPart.replace('beats', ''));
                    
                    let mode = 1;
                    if (command.includes('rainbow')) mode = 1;
                    else if (command.includes('arrow')) mode = 2;
                    else if (command.includes('text')) {
                        mode = 3;
                        // Check for text parameters
                        const textMatch = line.match(/text\('([^']+)'\)/);
                        if (textMatch) {
                            console.log('Raw text match:', textMatch[1]);
                            const words = textMatch[1].split(',').map(w => w.trim()).filter(w => w.length > 0);
                            const beatTime = (60 / currentBPM) * 1000;
                            const wordDuration = Math.max(1000, (beats * beatTime) / words.length);
                            
                            console.log('Parsed words:', words);
                            console.log('Word count:', words.length, 'Duration per word:', wordDuration);
                            
                            // Set custom text sequence before activating mode
                            const result = await apiCall('/text/sequence', 'POST', {
                                words: words.join(','),
                                duration: wordDuration
                            });
                            
                            if (result && result.status === 'ok') {
                                console.log('Custom text sequence set successfully');
                                // Small delay to ensure sequence is processed
                                await new Promise(resolve => setTimeout(resolve, 100));
                            } else {
                                console.error('Failed to set custom text sequence:', result);
                            }
                        } else {
                            console.log('No text parameters found in line:', line);
                        }
                    }
                    else if (command.includes('breakout')) mode = 4;
                    else if (command.includes('eye')) mode = 5;
                    else if (command.includes('physics')) mode = 6;
                    
                    await setMode(mode);
                    
                    const beatTime = (60 / currentBPM) * 1000;
                    await new Promise(resolve => setTimeout(resolve, beats * beatTime));
                }
            }
            
            if (scriptRunning) {
                document.getElementById('scriptStatus').textContent = 'Completed';
            }
        }
        
        function stopScript() {
            scriptRunning = false;
            document.getElementById('scriptStatus').textContent = 'Stopped';
            document.getElementById('scriptMode').textContent = 'Manual';
        }
        
        function pauseScript() {
            scriptPaused = !scriptPaused;
            document.getElementById('scriptStatus').textContent = scriptPaused ? 'Paused' : 'Running';
        }
        
        async function setMode(mode) {
            const result = await apiCall(`/mode/${mode}`, 'POST');
            updateStatus();
        }
        
        async function manualMode(mode) {
            stopScript();
            await setMode(mode);
            document.getElementById('scriptMode').textContent = 'Manual Override';
        }
        
        async function updateStatus() {
            const status = await apiCall('/status');
            if (status) {
                const modeNames = ['', 'Rainbow', 'Arrows', 'Text', 'Breakout', 'Eye'];
                document.getElementById('currentMode').textContent = modeNames[status.mode] || 'Unknown';
                document.getElementById('boardName').textContent = status.board_name || 'LED Controller';
                document.getElementById('wifiStatus').textContent = status.wifi_connected ? 'Connected' : 'Disconnected';
                
                if (status.bpm && status.bpm !== currentBPM) {
                    currentBPM = status.bpm;
                    document.getElementById('bpmDisplay').textContent = currentBPM;
                    document.getElementById('bpmValue').textContent = currentBPM;
                    document.getElementById('bpmSlider').value = currentBPM;
                }
            }
        }
        
        // Initialize
        updateStatus();
        setInterval(updateStatus, 3000);
        startBeatCounter();
    </script>
</body>
</html>)HTML";
    AsyncWebServerResponse* response = request->beginResponse(200, "text/html", html);
    response->addHeader("Cache-Control", "no-cache, no-store, must-revalidate");
    response->addHeader("Pragma", "no-cache");
    response->addHeader("Expires", "0");
    request->send(response);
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
  server.on("/mode/6", HTTP_POST, [](AsyncWebServerRequest *request) {
    extern bool autoCycle;
    MODE = 6;
    autoCycle = false; // Disable auto-cycle when user manually selects mode
    Serial.println(F("Web: Mode 6 (physics)"));
    request->send(200, "application/json", "{\"status\":\"ok\",\"mode\":6}");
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

  // BPM control endpoint - use simple path matching instead of regex
  server.on("/bpm", HTTP_POST, [](AsyncWebServerRequest *request) {
    if (request->hasParam("value", true)) {
      String bpmStr = request->getParam("value", true)->value();
      uint16_t bpm = bpmStr.toInt();
      if (bpm >= 60 && bpm <= 200) {
        animationBPM = bpm;
        Serial.print(F("Web: BPM set to "));
        Serial.println(bpm);
        request->send(200, "application/json", "{\"status\":\"ok\",\"bpm\":" + String(bpm) + "}");
      } else {
        request->send(400, "application/json", "{\"status\":\"error\",\"message\":\"BPM must be between 60-200\"}");
      }
    } else {
      request->send(400, "application/json", "{\"status\":\"error\",\"message\":\"Missing BPM value\"}");
    }
  });

  // Text sequence control endpoint
  server.on("/text/sequence", HTTP_POST, [](AsyncWebServerRequest *request) {
    if (request->hasParam("words", true)) {
      String wordsParam = request->getParam("words", true)->value();
      uint32_t duration = 2000; // Default 2 seconds
      
      if (request->hasParam("duration", true)) {
        duration = request->getParam("duration", true)->value().toInt();
        if (duration < 500) duration = 500; // Minimum 0.5 seconds
        if (duration > 10000) duration = 10000; // Maximum 10 seconds
      }
      
      // Parse comma-separated words (optimized for memory)
      String words[20];
      int wordCount = 0;
      
      // Convert to char array to avoid repeated String operations
      const char* wordStr = wordsParam.c_str();
      int len = wordsParam.length();
      int start = 0;
      
      for (int i = 0; i <= len && wordCount < 20; i++) {
        if (i == len || wordStr[i] == ',') {
          if (i > start) {
            // Extract word and trim whitespace manually to avoid String::trim()
            int wordStart = start;
            int wordEnd = i - 1;
            
            // Skip leading whitespace
            while (wordStart <= wordEnd && (wordStr[wordStart] == ' ' || wordStr[wordStart] == '\t')) {
              wordStart++;
            }
            
            // Skip trailing whitespace
            while (wordEnd >= wordStart && (wordStr[wordEnd] == ' ' || wordStr[wordEnd] == '\t')) {
              wordEnd--;
            }
            
            if (wordEnd >= wordStart) {
              // Create string from char range (more efficient than substring)
              words[wordCount].reserve(wordEnd - wordStart + 2);
              words[wordCount] = "";
              for (int j = wordStart; j <= wordEnd; j++) {
                words[wordCount] += wordStr[j];
              }
              wordCount++;
            }
          }
          start = i + 1;
        }
      }
      
      if (wordCount > 0) {
        // Check memory status before processing
        if (isMemoryLow()) {
          Serial.println(F("Web: Memory low, rejecting text sequence"));
          request->send(503, "application/json", "{\"status\":\"error\",\"message\":\"Memory low, cannot process sequence\"}");
          return;
        }
        
        setTextSequence(words, wordCount, duration);
        startTextSequence();
        Serial.print(F("Web: Custom text sequence set with "));
        Serial.print(wordCount);
        Serial.print(F(" words: "));
        for (int i = 0; i < wordCount; i++) {
          Serial.print(words[i]);
          if (i < wordCount - 1) Serial.print(", ");
        }
        Serial.println();
        request->send(200, "application/json", "{\"status\":\"ok\",\"word_count\":" + String(wordCount) + ",\"duration\":" + String(duration) + "}");
      } else {
        request->send(400, "application/json", "{\"status\":\"error\",\"message\":\"No valid words provided in sequence\"}");
      }
    } else {
      request->send(400, "application/json", "{\"status\":\"error\",\"message\":\"Missing words parameter\"}");
    }
  });

  // Text control endpoints
  server.on("/text/start", HTTP_POST, [](AsyncWebServerRequest *request) {
    startTextSequence();
    Serial.println(F("Web: Text sequence started"));
    request->send(200, "application/json", "{\"status\":\"ok\",\"action\":\"sequence_started\"}");
  });

  server.on("/text/stop", HTTP_POST, [](AsyncWebServerRequest *request) {
    stopTextSequence();
    Serial.println(F("Web: Text sequence stopped"));
    request->send(200, "application/json", "{\"status\":\"ok\",\"action\":\"sequence_stopped\"}");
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