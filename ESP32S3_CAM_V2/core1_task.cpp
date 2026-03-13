#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

#include "camera_module.h"
#include "psram_module.h"
#include "time_module.h"
#include "pir_sensor_module.h"
#include "board_config.h"

// --------- config ----------
static const TickType_t CAPTURE_INTERVAL   = pdMS_TO_TICKS(200); // ~5 FPS
static const TickType_t PIR_CHECK_INTERVAL = pdMS_TO_TICKS(50);  // ~20Hz
static const uint32_t  CAPTURE_WINDOW_SEC  = 5;

// --------- state ----------
static volatile uint32_t time_for_capture = 0;
static TaskHandle_t g_core1 = nullptr;

// --------- task ----------
static void core1_task(void* pv) {
  uint32_t seq = 0;
  TickType_t lastPir = 0, lastCap = 0, lastDec = 0;

  Serial.println("Core1: PIR + Capture -> PSRAM");
  pir_init();

  for (;;) {
    TickType_t now = xTaskGetTickCount();

    // PIR pulse trigger
    if (now - lastPir >= PIR_CHECK_INTERVAL) {
      lastPir = now;
      if (detect_pir_sensor()) {
        time_for_capture = CAPTURE_WINDOW_SEC;
        Serial.println("PIR trigger -> open capture window");
      }
    }

    // Capture when window open
    if (time_for_capture > 0 && now - lastCap >= CAPTURE_INTERVAL) {
      lastCap = now;

      camera_fb_t* fb = camera_capture();
      if (!fb) { vTaskDelay(pdMS_TO_TICKS(5)); continue; }

      uint16_t id; uint8_t* ptr;
      if (!psram_cap_acquire(&id, &ptr)) {
        camera_release(fb);
        vTaskDelay(pdMS_TO_TICKS(5));
        continue;
      }

      if (fb->len > PSRAM_CAP_BLOCK_SIZE) {
        psram_cap_release(id);
        camera_release(fb);
        vTaskDelay(pdMS_TO_TICKS(5));
        continue;
      }

      memcpy(ptr, fb->buf, fb->len);
      psram_cap_push(id, fb->len, getUnixTimeFull(), seq++);
      camera_release(fb);

      Serial.printf("CAP -> PSRAM seq=%u len=%u remain=%u\n",
                    seq-1, fb->len, time_for_capture);
    }

    // Countdown every 1s
    if (now - lastDec >= pdMS_TO_TICKS(1000)) {
      lastDec = now;
      if (time_for_capture > 0) time_for_capture--;
    }

    vTaskDelay(pdMS_TO_TICKS(5)); // yield
  }
}

void startCore1Task() {
  xTaskCreatePinnedToCore(
    core1_task, "core1_capture", 8192, nullptr, 2, &g_core1, 1
  );
}
