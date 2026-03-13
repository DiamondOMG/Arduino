#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include "core1_task.h"

// Task function รันบน Core 1
#include "camera_module.h"
#include "sdcard_module.h"
#include "time_module.h"

void camera_sd_task(void *pvParameters) {
  const TickType_t interval = pdMS_TO_TICKS(200); // 0.2 sec
  char path[64];

  Serial.println("Camera SD task started on Core 1");

  while (true) {
    camera_fb_t* fb = camera_capture();
    if (fb) {
      unsigned long long ts = getUnixTimeFull();
      snprintf(path, sizeof(path),
         "/%llu_DEV01.jpg", ts);

      sdcard_save_jpeg(path, fb);
      camera_release(fb);
    }

    vTaskDelay(interval);
  }
}

// ฟังก์ชันสำหรับสร้าง Task
void startCore1Task() {
  xTaskCreatePinnedToCore(
    camera_sd_task,
    "CameraSDTask",
    10000,
    NULL,
    2,
    NULL,
    1   // core1
  );
}

