#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

#include "psram_module.h"
#include "sdcard_module.h"
#include "wifi_module.h"
#include "esp_camera.h"
#include "board_config.h"

static TaskHandle_t g_core0 = nullptr;

static uint32_t g_send_slot  = 0;   // next slot to send
static uint32_t g_write_slot = 0;   // mirrors sd slotIndex (next slot to write)
static uint32_t g_sent_ok = 0, g_sent_fail = 0;

static void core0_task(void* pv) {
  // init pointers
  g_write_slot = sdcard_get_write_slot_index(); // usually 0 at boot
  g_send_slot  = g_write_slot;                  // no backlog at start

  uint32_t lastLog = 0;

  Serial.println("Core0: CAP->SD priority | idle: SD->SENDQ->POST");

  for (;;) {
    // ------------------------------------------------
    // 1) CAP priority: pop CAP queue -> write SD
    // ------------------------------------------------
    psram_cap_item_t cap;
    if (psram_cap_pop(&cap)) {
      uint8_t* ptr = psram_cap_ptr(cap.id);
      if (ptr) {
        camera_fb_t fake = {};
        fake.buf = ptr;
        fake.len = cap.len;

        uint32_t slot = 0;
        sdcard_write_slot(&fake, &slot);

        // update write pointer AFTER successful write
        g_write_slot = sdcard_get_write_slot_index();

        Serial.printf("CAP->SD | seq=%u len=%u slot=%u | send=%u write=%u\n",
                      cap.seq, cap.len, slot,
                      (unsigned)g_send_slot, (unsigned)g_write_slot);
      }
      psram_cap_release(cap.id);
      vTaskDelay(pdMS_TO_TICKS(1));
      continue;
    }

    // ------------------------------------------------
    // 2) If SENDQ has item: POST (no SD access here)
    // ------------------------------------------------
    psram_send_item_t it;
    if (psram_send_pop(&it)) {
      uint8_t* data = psram_send_ptr(it.id);
      if (data) {
        char filename[40];
        if (it.ts > 0) snprintf(filename, sizeof(filename), "%llu.jpg", (unsigned long long)it.ts);
        else snprintf(filename, sizeof(filename), "slot_%u.jpg", (unsigned)it.slot);

        bool ok = up_load_binary(data, it.len, filename);
        if (ok) g_sent_ok++; else g_sent_fail++;

        Serial.printf("POST %s | file=%s len=%u slot=%u ok=%u fail=%u\n",
                      ok ? "OK" : "FAIL",
                      filename, (unsigned)it.len, (unsigned)it.slot,
                      (unsigned)g_sent_ok, (unsigned)g_sent_fail);
      }
      psram_send_release(it.id);
      vTaskDelay(pdMS_TO_TICKS(1));
      continue;
    }

    // ------------------------------------------------
    // 3) Idle: load from SD -> SENDQ only if backlog exists
    // ------------------------------------------------
    if (g_send_slot != g_write_slot) {
      uint16_t sid;
      uint8_t* sbuf;

      if (psram_send_acquire(&sid, &sbuf)) {
        uint32_t len = 0;
        uint64_t ts = 0;

        if (sdcard_read_slot_to_buffer(g_send_slot, sbuf, PSRAM_SEND_BLOCK_SIZE, &len, &ts)) {
          psram_send_push(sid, len, ts, g_send_slot);
          Serial.printf("SD->SENDQ | slot=%u len=%u | send=%u write=%u\n",
                        (unsigned)g_send_slot, (unsigned)len,
                        (unsigned)g_send_slot, (unsigned)g_write_slot);

          // advance send pointer only on success
          g_send_slot++;
        } else {
          psram_send_release(sid);
          Serial.printf("SD read fail slot=%u (retry)\n", (unsigned)g_send_slot);

          // IMPORTANT: do NOT advance g_send_slot here
          vTaskDelay(pdMS_TO_TICKS(50));
        }
      }
    }

    // ------------------------------------------------
    // log status every 1s
    // ------------------------------------------------
    uint32_t now = millis();
    if (now - lastLog >= 1000) {
      Serial.printf("IDLE | capQ=%u sendQ=%u | send=%u write=%u\n",
                    (unsigned)psram_cap_queued(),
                    (unsigned)psram_send_queued(),
                    (unsigned)g_send_slot,
                    (unsigned)g_write_slot);
      lastLog = now;
    }

    vTaskDelay(pdMS_TO_TICKS(10));
  }
}

void startCore0Task() {
  xTaskCreatePinnedToCore(core0_task, "core0_task", 8192, nullptr, 2, &g_core0, 0);
}
