#include <LiquidCrystal_I2C.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <Preferences.h>
#include <WebServer.h>

// ==================== Hardware Setup ====================
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Pin Definitions
const int TRIGGER_PIN = 2;
const int ECHO_PIN = 4;
const int RELAY_PIN = 15;

// ==================== Network Credentials ====================
const char* WIFI_SSID = "omgdigital_4064";
const char* WIFI_PASSWORD = "60F&003ii4@4";

const char* API_USER = "api@omg.group";
const char* API_PASSWORD = "V041Digq";

// ==================== Web Server ====================
WebServer server(80);

// ==================== Configuration ====================
Preferences preferences;

// Detection & Timing Settings
float detectionDistanceCm = 90.0;
unsigned long relayOnDurationMs = 3000;
unsigned long trigger2DelayMs = 15000;

// Web Interface Credentials
String webUsername = "admin";
String webPassword = "admin";

// Screen Configuration
String screenIds[5];
String trigger1Name = "example";
String trigger2Name = "example2";

// Default Screen IDs
const char* DEFAULT_SCREEN_IDS[5] = {
  "A4AE125D4ACC",
  "A4AE125D42DE",
  "A4AE1252502C",
  "88308A5A19F5",
  "02002D3B3DBF"
};

// ==================== Configuration Management ====================
void loadConfiguration() {
  preferences.begin("config", true);
  
  detectionDistanceCm = preferences.getFloat("detect_cm", 90.0);
  relayOnDurationMs = preferences.getULong("relay_on", 3000);
  trigger2DelayMs = preferences.getULong("trig2_delay", 15000);
  
  webUsername = preferences.getString("web_user", "admin");
  webPassword = preferences.getString("web_pass", "admin");
  
  trigger1Name = preferences.getString("trig_name1", "example");
  trigger2Name = preferences.getString("trig_name2", "example2");
  
  for (int i = 0; i < 5; i++) {
    String key = "sid_" + String(i);
    screenIds[i] = preferences.getString(key.c_str(), "");
  }
  
  preferences.end();
}

void saveConfiguration() {
  preferences.begin("config", false);
  
  preferences.putFloat("detect_cm", detectionDistanceCm);
  preferences.putULong("relay_on", relayOnDurationMs);
  preferences.putULong("trig2_delay", trigger2DelayMs);
  
  preferences.putString("web_user", webUsername);
  preferences.putString("web_pass", webPassword);
  
  preferences.putString("trig_name1", trigger1Name);
  preferences.putString("trig_name2", trigger2Name);
  
  for (int i = 0; i < 5; i++) {
    String key = "sid_" + String(i);
    preferences.putString(key.c_str(), screenIds[i]);
  }
  
  preferences.end();
}

void initializeDefaultScreenIds() {
  bool needsSave = false;
  
  for (int i = 0; i < 5; i++) {
    if (screenIds[i].length() == 0) {
      screenIds[i] = DEFAULT_SCREEN_IDS[i];
      needsSave = true;
    }
  }
  
  if (needsSave) {
    saveConfiguration();
    Serial.println("Initialized default screen IDs");
  }
}

// ==================== WiFi Connection ====================
void connectToWiFi() {
  // ตั้ง Static IP
  IPAddress local_IP(192, 168, 0, 102);      // IP ที่ต้องการ
  IPAddress gateway(192, 168, 0, 1);         // Gateway ของ router
  IPAddress subnet(255, 255, 255, 0);        // Subnet mask
  IPAddress primaryDNS(8, 8, 8, 8);          // DNS (optional)
  IPAddress secondaryDNS(8, 8, 4, 4);        // DNS (optional)

  if (!WiFi.config(local_IP, gateway, subnet, primaryDNS, secondaryDNS)) {
    Serial.println("Static IP Failed to configure");
  }

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to WiFi");
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  Serial.println("\nWiFi Connected");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

// ==================== LCD Display ====================
void displayMessage(String message) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(message.substring(0, 16));
  
  if (message.length() > 16) {
    lcd.setCursor(0, 1);
    lcd.print(message.substring(16, 32));
  }
}

// ==================== Ultrasonic Sensor ====================
float measureDistance() {
  digitalWrite(TRIGGER_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIGGER_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIGGER_PIN, LOW);
  
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  
  if (duration <= 0 || duration >= 30000) {
    return -1;
  }
  
  return duration * 0.0343 / 2.0;
}

// ==================== API Communication ====================
String buildTriggerUrl(String screenId, String triggerName) {
  return "https://screens.omg.group/api/screen-trigger/" + 
         screenId + "?name=" + triggerName;
}

void sendTriggerToScreen(String screenId, String triggerName, int triggerNumber) {
  if (WiFi.status() != WL_CONNECTED || screenId.length() == 0) {
    return;
  }
  
  String url = buildTriggerUrl(screenId, triggerName);
  
  HTTPClient http;
  http.begin(url.c_str());
  http.setAuthorization(API_USER, API_PASSWORD);
  
  int responseCode = http.GET();
  
  Serial.printf("[TRIGGER%d] Screen: %s → HTTP %d\n", 
                triggerNumber, screenId.c_str(), responseCode);
  
  http.end();
}

void sendTrigger1ToAllScreens() {
  for (int i = 0; i < 5; i++) {
    sendTriggerToScreen(screenIds[i], trigger1Name, 1);
    delay(50);
  }
}

void sendTrigger2ToAllScreens() {
  for (int i = 0; i < 5; i++) {
    sendTriggerToScreen(screenIds[i], trigger2Name, 2);
    delay(50);
  }
}

// ==================== Relay & Detection Logic ====================
void handleDetectionAndRelay() {
  static bool isProcessing = false;
  if (isProcessing) return;
  isProcessing = true;
  
  static bool relayIsActive = false;
  static unsigned long relayDeactivationTime = 0;
  
  static bool inCooldownPeriod = false;
  static unsigned long cooldownEndTime = 0;
  
  static bool trigger2Pending = false;
  static unsigned long trigger2ScheduledTime = 0;
  
  if (trigger2Pending && millis() >= trigger2ScheduledTime) {
    sendTrigger2ToAllScreens();
    trigger2Pending = false;
  }
  
  if (inCooldownPeriod) {
    if (millis() >= cooldownEndTime) {
      inCooldownPeriod = false;
    }
    isProcessing = false;
    return;
  }
  
  if (relayIsActive && millis() >= relayDeactivationTime) {
    digitalWrite(RELAY_PIN, HIGH);
    relayIsActive = false;
    inCooldownPeriod = true;
    cooldownEndTime = millis() + 3000;
  }
  
  if (!relayIsActive && !inCooldownPeriod) {
    float distance = measureDistance();
    
    if (distance > 0 && distance < detectionDistanceCm) {
      digitalWrite(RELAY_PIN, LOW);
      relayIsActive = true;
      relayDeactivationTime = millis() + relayOnDurationMs;
      
      sendTrigger1ToAllScreens();
      
      trigger2Pending = true;
      trigger2ScheduledTime = millis() + trigger2DelayMs;
    }
  }
  
  isProcessing = false;
}

// ==================== Web Server Handlers ====================
bool checkAuthentication() {
  if (!server.authenticate(webUsername.c_str(), webPassword.c_str())) {
    server.requestAuthentication();
    return false;
  }
  return true;
}

void handleRoot() {
  if (!checkAuthentication()) return;
  
  String html = R"rawliteral(
<!DOCTYPE html>
<html lang="th">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Configuration</title>
    <style>
        * {
            margin: 0;
            padding: 0;
            box-sizing: border-box;
        }
        body {
            font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', Arial, sans-serif;
            background: #f5f5f5;
            padding: 16px;
            line-height: 1.6;
        }
        .container {
            max-width: 600px;
            margin: 0 auto;
            background: white;
            border-radius: 12px;
            box-shadow: 0 2px 8px rgba(0,0,0,0.1);
            overflow: hidden;
        }
        .header {
            background: #2196F3;
            color: white;
            padding: 20px;
            text-align: center;
        }
        .header h1 {
            font-size: 24px;
            font-weight: 600;
        }
        .content {
            padding: 20px;
        }
        .section {
            margin-bottom: 24px;
        }
        .section-title {
            font-size: 16px;
            font-weight: 600;
            color: #333;
            margin-bottom: 12px;
            padding-bottom: 8px;
            border-bottom: 2px solid #e0e0e0;
        }
        .form-group {
            margin-bottom: 16px;
        }
        label {
            display: block;
            font-size: 14px;
            color: #666;
            margin-bottom: 6px;
        }
        input[type="text"],
        input[type="number"] {
            width: 100%;
            padding: 12px;
            border: 1px solid #ddd;
            border-radius: 6px;
            font-size: 16px;
            transition: border-color 0.3s;
        }
        input:focus {
            outline: none;
            border-color: #2196F3;
        }
        .btn {
            width: 100%;
            padding: 14px;
            background: #2196F3;
            color: white;
            border: none;
            border-radius: 6px;
            font-size: 16px;
            font-weight: 600;
            cursor: pointer;
            transition: background 0.3s;
        }
        .btn:hover {
            background: #1976D2;
        }
        .btn:active {
            background: #1565C0;
        }
        .message {
            padding: 12px;
            border-radius: 6px;
            margin-bottom: 16px;
            display: none;
        }
        .message.success {
            background: #E8F5E9;
            color: #2E7D32;
            border: 1px solid #A5D6A7;
        }
        .message.error {
            background: #FFEBEE;
            color: #C62828;
            border: 1px solid #EF9A9A;
        }
        .screen-id-group {
            background: #f9f9f9;
            padding: 12px;
            border-radius: 6px;
            margin-bottom: 12px;
        }
        .screen-id-group label {
            font-weight: 500;
            color: #333;
        }
    </style>
</head>
<body>
    <div class="container">
        <div class="header">
            <h1>⚙️ Configuration</h1>
        </div>
        <div class="content">
            <div id="message" class="message"></div>
            
            <form id="configForm" onsubmit="saveConfig(event)">
                <div class="section">
                    <div class="section-title">Detection Settings</div>
                    <div class="form-group">
                        <label>Detection Distance (cm)</label>
                        <input type="number" id="detectDistance" step="0.1" required>
                    </div>
                    <div class="form-group">
                        <label>Relay ON Duration (ms)</label>
                        <input type="number" id="relayDuration" required>
                    </div>
                    <div class="form-group">
                        <label>Trigger 2 Delay (ms)</label>
                        <input type="number" id="trigger2Delay" required>
                    </div>
                </div>

                <div class="section">
                    <div class="section-title">Trigger Names</div>
                    <div class="form-group">
                        <label>Trigger 1 Name</label>
                        <input type="text" id="trigger1Name" required>
                    </div>
                    <div class="form-group">
                        <label>Trigger 2 Name</label>
                        <input type="text" id="trigger2Name" required>
                    </div>
                </div>

                <div class="section">
                    <div class="section-title">Screen IDs</div>
                    <div class="screen-id-group">
                        <label>Screen 1</label>
                        <input type="text" id="screen0" required>
                    </div>
                    <div class="screen-id-group">
                        <label>Screen 2</label>
                        <input type="text" id="screen1" required>
                    </div>
                    <div class="screen-id-group">
                        <label>Screen 3</label>
                        <input type="text" id="screen2" required>
                    </div>
                    <div class="screen-id-group">
                        <label>Screen 4</label>
                        <input type="text" id="screen3" required>
                    </div>
                    <div class="screen-id-group">
                        <label>Screen 5</label>
                        <input type="text" id="screen4" required>
                    </div>
                </div>

                <button type="submit" class="btn">💾 Save Configuration</button>
            </form>
        </div>
    </div>

    <script>
        function showMessage(text, type) {
            const msg = document.getElementById('message');
            msg.textContent = text;
            msg.className = 'message ' + type;
            msg.style.display = 'block';
            setTimeout(() => {
                msg.style.display = 'none';
            }, 3000);
        }

        function loadConfig() {
            fetch('/api/config')
                .then(response => response.json())
                .then(data => {
                    document.getElementById('detectDistance').value = data.detectDistance;
                    document.getElementById('relayDuration').value = data.relayDuration;
                    document.getElementById('trigger2Delay').value = data.trigger2Delay;
                    document.getElementById('trigger1Name').value = data.trigger1Name;
                    document.getElementById('trigger2Name').value = data.trigger2Name;
                    for (let i = 0; i < 5; i++) {
                        document.getElementById('screen' + i).value = data.screenIds[i];
                    }
                })
                .catch(err => {
                    showMessage('Failed to load configuration', 'error');
                });
        }

        function saveConfig(event) {
            event.preventDefault();
            
            const data = {
                detectDistance: parseFloat(document.getElementById('detectDistance').value),
                relayDuration: parseInt(document.getElementById('relayDuration').value),
                trigger2Delay: parseInt(document.getElementById('trigger2Delay').value),
                trigger1Name: document.getElementById('trigger1Name').value,
                trigger2Name: document.getElementById('trigger2Name').value,
                screenIds: [
                    document.getElementById('screen0').value,
                    document.getElementById('screen1').value,
                    document.getElementById('screen2').value,
                    document.getElementById('screen3').value,
                    document.getElementById('screen4').value
                ]
            };

            fetch('/api/config', {
                method: 'POST',
                headers: { 'Content-Type': 'application/json' },
                body: JSON.stringify(data)
            })
            .then(response => response.json())
            .then(result => {
                if (result.success) {
                    showMessage('✅ Configuration saved successfully!', 'success');
                } else {
                    showMessage('❌ Failed to save configuration', 'error');
                }
            })
            .catch(err => {
                showMessage('❌ Error saving configuration', 'error');
            });
        }

        window.onload = loadConfig;
    </script>
</body>
</html>
)rawliteral";
  
  server.send(200, "text/html", html);
}

void handleGetConfig() {
  if (!checkAuthentication()) return;
  
  String json = "{";
  json += "\"detectDistance\":" + String(detectionDistanceCm) + ",";
  json += "\"relayDuration\":" + String(relayOnDurationMs) + ",";
  json += "\"trigger2Delay\":" + String(trigger2DelayMs) + ",";
  json += "\"trigger1Name\":\"" + trigger1Name + "\",";
  json += "\"trigger2Name\":\"" + trigger2Name + "\",";
  json += "\"screenIds\":[";
  for (int i = 0; i < 5; i++) {
    json += "\"" + screenIds[i] + "\"";
    if (i < 4) json += ",";
  }
  json += "]}";
  
  server.send(200, "application/json", json);
}

void handleSaveConfig() {
  if (!checkAuthentication()) return;
  
  if (server.hasArg("plain")) {
    String body = server.arg("plain");
    
    // Parse JSON manually (simple parsing)
    int idx;
    
    // Parse detectDistance
    idx = body.indexOf("\"detectDistance\":");
    if (idx >= 0) {
      detectionDistanceCm = body.substring(idx + 17).toFloat();
    }
    
    // Parse relayDuration
    idx = body.indexOf("\"relayDuration\":");
    if (idx >= 0) {
      relayOnDurationMs = body.substring(idx + 16).toInt();
    }
    
    // Parse trigger2Delay
    idx = body.indexOf("\"trigger2Delay\":");
    if (idx >= 0) {
      trigger2DelayMs = body.substring(idx + 16).toInt();
    }
    
    // Parse trigger1Name
    idx = body.indexOf("\"trigger1Name\":\"");
    if (idx >= 0) {
      int start = idx + 16;
      int end = body.indexOf("\"", start);
      trigger1Name = body.substring(start, end);
    }
    
    // Parse trigger2Name
    idx = body.indexOf("\"trigger2Name\":\"");
    if (idx >= 0) {
      int start = idx + 16;
      int end = body.indexOf("\"", start);
      trigger2Name = body.substring(start, end);
    }
    
    // Parse screenIds array
    idx = body.indexOf("\"screenIds\":[");
    if (idx >= 0) {
      String screenIdsStr = body.substring(idx + 13);
      int endIdx = screenIdsStr.indexOf("]");
      screenIdsStr = screenIdsStr.substring(0, endIdx);
      
      int screenIdx = 0;
      int pos = 0;
      while (pos < screenIdsStr.length() && screenIdx < 5) {
        int quoteStart = screenIdsStr.indexOf("\"", pos);
        if (quoteStart < 0) break;
        int quoteEnd = screenIdsStr.indexOf("\"", quoteStart + 1);
        if (quoteEnd < 0) break;
        
        screenIds[screenIdx] = screenIdsStr.substring(quoteStart + 1, quoteEnd);
        screenIdx++;
        pos = quoteEnd + 1;
      }
    }
    
    saveConfiguration();
    
    server.send(200, "application/json", "{\"success\":true}");
  } else {
    server.send(400, "application/json", "{\"success\":false}");
  }
}

void setupWebServer() {
  server.on("/", handleRoot);
  server.on("/api/config", HTTP_GET, handleGetConfig);
  server.on("/api/config", HTTP_POST, handleSaveConfig);
  
  server.begin();
  Serial.println("Web server started");
}

// ==================== Authentication ====================
bool authenticateUser(String username, String password) {
  return (username == webUsername && password == webPassword);
}

// ==================== Setup ====================
void setup() {
  Serial.begin(115200);
  Serial.println("\n=== System Starting ===");
  
  loadConfiguration();
  initializeDefaultScreenIds();
  
  connectToWiFi();
  setupWebServer();
  
  pinMode(TRIGGER_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT_PULLDOWN);
  pinMode(RELAY_PIN, OUTPUT);
  
  digitalWrite(TRIGGER_PIN, LOW);
  digitalWrite(RELAY_PIN, HIGH);
  
  lcd.init();
  lcd.backlight();
  displayMessage("IP:" + WiFi.localIP().toString());
  
  Serial.println("=== System Ready ===");
  Serial.print("Web Config: http://");
  Serial.println(WiFi.localIP());
}

// ==================== Main Loop ====================
void loop() {
  server.handleClient();
  handleDetectionAndRelay();
}