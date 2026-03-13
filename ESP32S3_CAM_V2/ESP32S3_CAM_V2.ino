#include <Arduino.h>

#include "wifi_module.h"
#include "camera_module.h"
#include "sdcard_module.h"
#include "time_module.h"
#include "psram_module.h"

#include "core0_task.h"
#include "core1_task.h"

void setup() {
  Serial.begin(115200);
  Serial.println("\n--- Camera AI Start ---");

  wifi_init();

  psram_init();      // ต้องมาก่อน
  camera_init();

  sdcard_init();
  sdcard_prepare_capture_file();

  time_init();

  startCore0Task();  // SD owner
  startCore1Task();  // Capture
}

void loop() {
}
