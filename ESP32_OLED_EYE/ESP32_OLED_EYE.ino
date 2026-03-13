#include "display.h"
#include "eye_mode.h"
#include "table_mode.h"
#include "schedule_mode.h"
#include "line_noti_mode.h"
#include "input.h"
#include "wifi_module.h"
#include "mqtt_client.h"

enum AppMode {
  MODE_EYE,
  MODE_TABLE,
  MODE_SCHEDULE,
  MODE_NOTI
};

// Default to MODE_EYE
static AppMode currentMode = MODE_EYE;
static unsigned long lastModeChange = 0;
const int BUZZER_PIN = 4;

void setup() {
  Serial.begin(115200);
  delay(1000); 
  Serial.println("\n=== ESP32 OLED App Starting ===");

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  input_init();
  display_init(); 
  
  Serial.println("System: Initializing modules...");
  
  wifi_init();
  mqtt_init();
  eye_mode_init();
  table_mode_init();
  schedule_mode_init();
  line_noti_init();

  Serial.println("System: Ready!");
}

void loop() {
  input_update();
  wifi_update();
  mqtt_update();

  unsigned long now = millis();

  // 1. MQTT Notification Interrupt
  if (mqtt_has_new_noti()) {
    currentMode = MODE_NOTI;
    lastModeChange = now;
    Serial.println("-> Switching to MODE_NOTI (Notification Interrupt)");
    
    // 3 Beeps for Notification
    for(int i=0; i<3; i++) {
        tone(BUZZER_PIN, 2500, 100);
        delay(150);
    }
  }

  // 2. Auto-revert logic
  if (currentMode != MODE_EYE) {
    unsigned long timeout = (currentMode == MODE_NOTI) ? 60000 : 300000; // 1 min for Noti, 5 min others
    if (now - lastModeChange > timeout) {
      currentMode = MODE_EYE;
      lastModeChange = now;
      if (currentMode == MODE_NOTI) line_noti_clear();
      Serial.println("-> Auto-revert to MODE_EYE");
    }
  }

  // 3. Check for Schedule Alert
  if (schedule_mode_check_alert()) {
    currentMode = MODE_SCHEDULE;
    lastModeChange = now;
    Serial.println("!!! ALERT: Schedule Matched !!!");
    tone(BUZZER_PIN, 2500, 400); 
  }

  // Mode button handling
  if (input_btn_mode()) {
    lastModeChange = now;
    if (currentMode == MODE_EYE) {
      currentMode = MODE_TABLE;
      Serial.println("-> Mode: TABLE");
    } else if (currentMode == MODE_TABLE) {
      currentMode = MODE_SCHEDULE;
      Serial.println("-> Mode: SCHEDULE");
    } else {
      currentMode = MODE_EYE;
      Serial.println("-> Mode: EYE");
    }
  }

  // Action button (Emotion/Scroll) handling
  if (input_btn_action()) {
    lastModeChange = now;
    if (currentMode == MODE_EYE) {
      eye_mode_on_action();
    } else if (currentMode == MODE_TABLE) {
      table_mode_scroll_down();
    } else if (currentMode == MODE_SCHEDULE) {
      schedule_mode_next();
    }
  }

  // Render based on mode
  if (currentMode == MODE_EYE) {
    eye_mode_update();
  } else if (currentMode == MODE_TABLE) {
    table_mode_update();
  } else if (currentMode == MODE_SCHEDULE) {
    schedule_mode_update();
  } else if (currentMode == MODE_NOTI) {
    line_noti_update();
  }

  delay(20); // ~50 FPS
}