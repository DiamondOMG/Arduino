#include "display.h"
#include "eye_mode.h"
#include "table_mode.h"
#include "input.h"
#include "network_module.h"
#include "mqtt_client.h"

enum AppMode { MODE_EYE, MODE_TABLE };
static AppMode currentMode = MODE_EYE;

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("=== Robot Eye Display ===");

  display_init();
  eye_mode_init();
  table_mode_init();
  input_init();
  network_init();
  mqtt_init();

  Serial.println("Ready!");
}

void loop() {
  input_update();
  network_update();
  mqtt_update();

  // GPIO5: สลับ Mode (Eye ↔ Table)
  if (input_btn_mode()) {
    currentMode = (currentMode == MODE_EYE) ? MODE_TABLE : MODE_EYE;
    Serial.printf("Mode: %s\n", currentMode == MODE_EYE ? "EYE" : "TABLE");
  }

  // GPIO4: ขึ้นอยู่กับ Mode ปัจจุบัน
  if (currentMode == MODE_EYE) {
    if (input_btn_action()) {
      EyeEmotion next = (EyeEmotion)((eye_mode_get_emotion() + 1) % EMOTION_COUNT);
      eye_mode_set_emotion(next);
      Serial.printf("Emotion: %s\n", eye_mode_emotion_name());
    }
    eye_mode_update();
  } else {
    if (input_btn_action()) {
      table_mode_scroll_down();
    }
    table_mode_update();
  }

  delay(16);
}
