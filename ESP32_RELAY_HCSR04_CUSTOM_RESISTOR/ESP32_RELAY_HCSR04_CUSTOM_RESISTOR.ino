#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27,16,2);  // ถ้าไม่ขึ้นลอง 0x3F
#define TRIGGER_PIN  2
#define ECHO_PIN     4
#include <WiFi.h>
#include <HTTPClient.h>

// ==== WiFi Login ====
const char* ssid = "omgdigital_4064";
const char* password = "60F&003ii4@4";

// ==== Basic Auth ====
const char* httpUser = "api@omg.group";
const char* httpPass = "V041Digq";

// ==== URLs ====
const char* urls[5] = {
  "https://screens.omg.group/api/screen-trigger/A4AE125D4ACC?name=example",
  "https://screens.omg.group/api/screen-trigger/A4AE125D42DE?name=example",
  "https://screens.omg.group/api/screen-trigger/A4AE1252502C?name=example",
  "https://screens.omg.group/api/screen-trigger/0200FE702FE0?name=example",
  "https://screens.omg.group/api/screen-trigger/02002D3B3DBF?name=example"
};

const char* urls2[5] = {
  "https://screens.omg.group/api/screen-trigger/A4AE125D4ACC?name=example2",
  "https://screens.omg.group/api/screen-trigger/A4AE125D42DE?name=example2",
  "https://screens.omg.group/api/screen-trigger/A4AE1252502C?name=example2",
  "https://screens.omg.group/api/screen-trigger/0200FE702FE0?name=example2",
  "https://screens.omg.group/api/screen-trigger/02002D3B3DBF?name=example2"
};


const long PRINT_INTERVAL    = 1000;  // พิมพ์ระยะทางทุก 1 วินาที
const long DETECT_INTERVAL   = 10;    // ตรวจจับทุก 10ms

unsigned long previousPrintMillis  = 0;
unsigned long previousDetectMillis = 0;

void setup() {
    Serial.begin(115200);
        // --- WiFi ---
    WiFi.begin(ssid, password);
    Serial.print("Connecting WiFi");
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("\nWiFi Connected!");
    pinMode(TRIGGER_PIN, OUTPUT);
    pinMode(ECHO_PIN, INPUT_PULLDOWN);
    digitalWrite(TRIGGER_PIN, LOW);
    
    Serial.println("HC-SR04 Ready – No class version");
    Serial.println("Print every 1s + Fast DETECT every 10ms");
    Serial.println("-------------------------------------------");
    pinMode(15, OUTPUT);
    digitalWrite(15, HIGH);   // NC mode – ปกติเปิด
    lcd.init();
    lcd.backlight();
    lcd.clear();
    lcdShow("Hello");
    
}

void loop() {
    //printDistanceTask();
    //fastDetectTask();
    monitor_relay();
    //printTask();
}

// ฟังก์ชันอ่านระยะทางดิบ (ใช้ร่วมกันได้เลย)
float readDistance() {
    digitalWrite(TRIGGER_PIN, LOW);
    delayMicroseconds(2);
    digitalWrite(TRIGGER_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIGGER_PIN, LOW);

    long duration = pulseIn(ECHO_PIN, HIGH, 30000);  // timeout 30ms

    // ถ้าไม่เจอ echo หรือค่าผิดปกติ
    if (duration <= 0 || duration >= 30000) {
        return -1;  // ให้ถือว่าไม่เจออะไร
    }

    float distance = duration * 0.0343 / 2.0;
    return distance;
}


// พิมพ์ระยะทางทุก 1 วินาที
void printDistanceTask() {
    unsigned long now = millis();
    if (now - previousPrintMillis >= PRINT_INTERVAL) {
        previousPrintMillis = now;

        float d = readDistance();
        Serial.print("Distance: ");
        if (d > 0 && d <= 400) {
            Serial.print(d, 1);
            Serial.println(" cm");
        } else {
            Serial.println("Out of range");
        }
    }
}

// ตรวจจับเร็วทุก 10ms → พิมพ์ DETECTED! ทันที
void fastDetectTask() {
    unsigned long now = millis();
    if (now - previousDetectMillis >= DETECT_INTERVAL) {
        previousDetectMillis = now;

        float d = readDistance();
        if (d > 0 && d < 200.0) {
            Serial.println("DETECTED!");
        }
    }
}

void monitor_relay() {
  static bool isRunning = false;
  if (isRunning) return;
  isRunning = true;

  static unsigned long relayOffTime = 0;
  static bool relayActive = false;
  static bool delayAfterOff = false;
  static unsigned long delayUntil = 0;

  // ---- ยิง trigger2 ----
  static bool pendingTrigger2 = false;
  static unsigned long trigger2Time = 0;

  if (pendingTrigger2 && millis() >= trigger2Time) {
    triggerAllScreens2();
    pendingTrigger2 = false;
  }

  if (delayAfterOff) {
    if (millis() >= delayUntil) {
      delayAfterOff = false;
    }
    isRunning = false;
    return;
  }

  if (relayActive && millis() >= relayOffTime) {
    digitalWrite(15, HIGH);
    relayActive = false;
    delayAfterOff = true;
    delayUntil = millis() + 3000;
  }

  if (!relayActive && !delayAfterOff) {
    float d = readDistance();
    if (d > 0 && d < 90.0) {
      digitalWrite(15, LOW);
      relayActive = true;
      relayOffTime = millis() + 3000;

      triggerAllScreens();
      pendingTrigger2 = true;
      trigger2Time = millis() + 15000;
    }
  }

  isRunning = false;
}

int readPot() {
  return analogRead(34);  // 0-4095
}

void printTask() {
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint >= 1000) {
    lastPrint = millis();
    int pot = readPot();
    Serial.print("Pot value: ");
    Serial.println(pot);
    // lcdShow("Pot: " + String(pot));  // เพิ่มแค่บรรทัดนี้
  }
}

void lcdShow(String text) {
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print(text.substring(0,16));
  if(text.length()>16){
    lcd.setCursor(0,1);
    lcd.print(text.substring(16,32));
  }
}

void triggerAllScreens() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi not connected!");
    return;
  }

  HTTPClient http;

  for (int i = 0; i < 5; i++) {
    http.begin(urls[i]);
    http.setAuthorization(httpUser, httpPass);

    int code = http.GET();
    Serial.printf("[HTTP] GET %s → %d\n", urls[i], code);

    http.end();
    delay(200);  // กันยิงถี่เกินไป
  }
}

void triggerAllScreens2() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi not connected!");
    return;
  }

  HTTPClient http;

  for (int i = 0; i < 5; i++) {
    http.begin(urls2[i]);
    http.setAuthorization(httpUser, httpPass);

    int code = http.GET();
    Serial.printf("[HTTP] GET %s → %d\n", urls2[i], code);

    http.end();
    delay(200);  // กันยิงถี่เกินไป
  }
}