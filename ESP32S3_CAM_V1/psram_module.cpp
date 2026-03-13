#include "psram_module.h"
#include <Arduino.h>
#include "board_config.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "esp_heap_caps.h"

static uint8_t* g_pool = nullptr;
static bool g_used[PSRAM_POOL_BLOCKS];
static QueueHandle_t g_q = nullptr;

static uint32_t g_drop = 0;

static inline uint8_t* blk(uint16_t id) {
  return g_pool + (uint32_t)id * (uint32_t)PSRAM_BLOCK_SIZE;
}

bool psram_init() {
  if (!psramFound()) {
    Serial.println("PSRAM NOT FOUND");
    return false;
  }

  if (g_pool) return true;

  size_t total = (size_t)PSRAM_POOL_BLOCKS * (size_t)PSRAM_BLOCK_SIZE;
  g_pool = (uint8_t*)heap_caps_malloc(total, MALLOC_CAP_SPIRAM);
  if (!g_pool) {
    Serial.printf("PSRAM malloc fail: %u bytes\n", (unsigned)total);
    return false;
  }

  memset(g_used, 0, sizeof(g_used));

  g_q = xQueueCreate(PSRAM_QUEUE_LEN, sizeof(psram_item_t));
  if (!g_q) {
    Serial.println("PSRAM queue create fail");
    return false;
  }

  Serial.printf("PSRAM OK: %u blocks x %u bytes = %u bytes\n",
                (unsigned)PSRAM_POOL_BLOCKS,
                (unsigned)PSRAM_BLOCK_SIZE,
                (unsigned)total);
  return true;
}

bool psram_acquire(uint16_t* out_id, uint8_t** out_ptr) {
  if (!g_pool || !out_id || !out_ptr) return false;

  for (uint16_t i = 0; i < PSRAM_POOL_BLOCKS; i++) {
    if (!g_used[i]) {
      g_used[i] = true;
      *out_id = i;
      *out_ptr = blk(i);
      return true;
    }
  }
  return false;
}

bool psram_push(uint16_t id, uint32_t len, uint64_t ts, uint32_t seq) {
  if (!g_q || !g_pool) return false;
  if (id >= PSRAM_POOL_BLOCKS) return false;
  if (len == 0 || len > PSRAM_BLOCK_SIZE) {
    psram_release(id);
    return false;
  }

  // ถ้าคิวเต็ม -> drop oldest (ตามที่คุณต้องการ)
  if (uxQueueSpacesAvailable(g_q) == 0) {
    psram_item_t old;
    if (xQueueReceive(g_q, &old, 0) == pdTRUE) {
      psram_release(old.id);
      g_drop++;
    }
  }

  psram_item_t it = { id, len, ts, seq };
  if (xQueueSend(g_q, &it, 0) != pdTRUE) {
    psram_release(id);
    g_drop++;
    return false;
  }
  return true;
}

bool psram_pop(psram_item_t* out) {
  if (!g_q || !out) return false;
  return xQueueReceive(g_q, out, 0) == pdTRUE;
}

uint8_t* psram_ptr(uint16_t id) {
  if (!g_pool || id >= PSRAM_POOL_BLOCKS) return nullptr;
  return blk(id);
}

void psram_release(uint16_t id) {
  if (id < PSRAM_POOL_BLOCKS) g_used[id] = false;
}

uint32_t psram_dropped() { return g_drop; }

uint32_t psram_free() {
  uint32_t c = 0;
  for (uint16_t i = 0; i < PSRAM_POOL_BLOCKS; i++) if (!g_used[i]) c++;
  return c;
}

uint32_t psram_queued() {
  if (!g_q) return 0;
  return (uint32_t)uxQueueMessagesWaiting(g_q);
}
