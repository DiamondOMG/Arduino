#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include "core1_task.h"
#include "wifi_module.h"
#include "camera_module.h"
#include "sdcard_module.h"
#include "time_module.h"

// ----------------------------------------------------
// Setup
// ----------------------------------------------------
void setup() {
  Serial.begin(115200);
  Serial.println("\n--- Final Multitasking Demo Started (Core0 + Core1) ---");
  wifi_init();
  camera_init();
  sdcard_init();
  sdcard_prepare_capture_file();
  // เรียกฟังก์ชันสร้าง Task ใน core1_task.cpp
  time_init();
  unsigned long long get_time = getUnixTimeFull();
  Serial.println(get_time);
  startCore1Task();
}

void loop() {
}
