#include "psram_module.h"
#include <Arduino.h>
#include "board_config.h"

#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/semphr.h"
#include "esp_heap_caps.h"

// ===========================
// CAP pool (camera -> psram -> SD)
// ===========================
static uint8_t* g_cap_pool = nullptr;
static bool g_cap_used[PSRAM_CAP_POOL_BLOCKS];
static QueueHandle_t g_cap_q = nullptr;
static SemaphoreHandle_t g_cap_mu = nullptr;
static uint32_t g_cap_drop = 0;

static inline uint8_t* cap_blk(uint16_t id) {
  return g_cap_pool + (uint32_t)id * (uint32_t)PSRAM_CAP_BLOCK_SIZE;
}

// ===========================
// SEND pool (SD -> psram -> POST)
// ===========================
static uint8_t* g_send_pool = nullptr;
static bool g_send_used[PSRAM_SEND_POOL_BLOCKS];
static QueueHandle_t g_send_q = nullptr;
static SemaphoreHandle_t g_send_mu = nullptr;
static uint32_t g_send_drop = 0;

static inline uint8_t* send_blk(uint16_t id) {
  return g_send_pool + (uint32_t)id * (uint32_t)PSRAM_SEND_BLOCK_SIZE;
}

// ===========================
// Init
// ===========================
bool psram_init() {
  if (!psramFound()) {
    Serial.println("PSRAM NOT FOUND");
    return false;
  }
  if (g_cap_pool && g_send_pool) return true;

  // ---- CAP ----
  if (!g_cap_pool) {
    g_cap_mu = xSemaphoreCreateMutex();
    if (!g_cap_mu) return false;

    size_t total = (size_t)PSRAM_CAP_POOL_BLOCKS * (size_t)PSRAM_CAP_BLOCK_SIZE;
    g_cap_pool = (uint8_t*)heap_caps_malloc(total, MALLOC_CAP_SPIRAM);
    if (!g_cap_pool) {
      Serial.printf("CAP pool malloc fail: %u bytes\n", (unsigned)total);
      return false;
    }

    memset(g_cap_used, 0, sizeof(g_cap_used));
    g_cap_q = xQueueCreate(PSRAM_CAP_QUEUE_LEN, sizeof(psram_cap_item_t));
    if (!g_cap_q) {
      Serial.println("CAP queue create fail");
      return false;
    }

    Serial.printf("PSRAM CAP OK: %u blocks x %u bytes\n",
                  (unsigned)PSRAM_CAP_POOL_BLOCKS,
                  (unsigned)PSRAM_CAP_BLOCK_SIZE);
  }

  // ---- SEND ----
  if (!g_send_pool) {
    g_send_mu = xSemaphoreCreateMutex();
    if (!g_send_mu) return false;

    size_t total = (size_t)PSRAM_SEND_POOL_BLOCKS * (size_t)PSRAM_SEND_BLOCK_SIZE;
    g_send_pool = (uint8_t*)heap_caps_malloc(total, MALLOC_CAP_SPIRAM);
    if (!g_send_pool) {
      Serial.printf("SEND pool malloc fail: %u bytes\n", (unsigned)total);
      return false;
    }

    memset(g_send_used, 0, sizeof(g_send_used));
    g_send_q = xQueueCreate(PSRAM_SEND_QUEUE_LEN, sizeof(psram_send_item_t));
    if (!g_send_q) {
      Serial.println("SEND queue create fail");
      return false;
    }

    Serial.printf("PSRAM SEND OK: %u blocks x %u bytes\n",
                  (unsigned)PSRAM_SEND_POOL_BLOCKS,
                  (unsigned)PSRAM_SEND_BLOCK_SIZE);
  }

  return true;
}

// ===========================
// CAP API
// ===========================
bool psram_cap_acquire(uint16_t* out_id, uint8_t** out_ptr) {
  if (!g_cap_pool || !out_id || !out_ptr) return false;

  if (xSemaphoreTake(g_cap_mu, portMAX_DELAY) != pdTRUE) return false;
  for (uint16_t i = 0; i < PSRAM_CAP_POOL_BLOCKS; i++) {
    if (!g_cap_used[i]) {
      g_cap_used[i] = true;
      *out_id = i;
      *out_ptr = cap_blk(i);
      xSemaphoreGive(g_cap_mu);
      return true;
    }
  }
  xSemaphoreGive(g_cap_mu);
  return false;
}

void psram_cap_release(uint16_t id) {
  if (id >= PSRAM_CAP_POOL_BLOCKS) return;
  if (xSemaphoreTake(g_cap_mu, portMAX_DELAY) == pdTRUE) {
    g_cap_used[id] = false;
    xSemaphoreGive(g_cap_mu);
  }
}

uint8_t* psram_cap_ptr(uint16_t id) {
  if (!g_cap_pool || id >= PSRAM_CAP_POOL_BLOCKS) return nullptr;
  return cap_blk(id);
}

bool psram_cap_push(uint16_t id, uint32_t len, uint64_t ts, uint32_t seq) {
  if (!g_cap_q || !g_cap_pool) return false;
  if (id >= PSRAM_CAP_POOL_BLOCKS) return false;
  if (len == 0 || len > PSRAM_CAP_BLOCK_SIZE) {
    psram_cap_release(id);
    return false;
  }

  // drop oldest if full
  if (uxQueueSpacesAvailable(g_cap_q) == 0) {
    psram_cap_item_t old;
    if (xQueueReceive(g_cap_q, &old, 0) == pdTRUE) {
      psram_cap_release(old.id);
      g_cap_drop++;
    }
  }

  psram_cap_item_t it = { id, len, ts, seq };
  if (xQueueSend(g_cap_q, &it, 0) != pdTRUE) {
    psram_cap_release(id);
    g_cap_drop++;
    return false;
  }
  return true;
}

bool psram_cap_pop(psram_cap_item_t* out) {
  if (!g_cap_q || !out) return false;
  return xQueueReceive(g_cap_q, out, 0) == pdTRUE;
}

uint32_t psram_cap_queued() {
  if (!g_cap_q) return 0;
  return (uint32_t)uxQueueMessagesWaiting(g_cap_q);
}

uint32_t psram_cap_dropped() { return g_cap_drop; }

// ===========================
// SEND API
// ===========================
bool psram_send_acquire(uint16_t* out_id, uint8_t** out_ptr) {
  if (!g_send_pool || !out_id || !out_ptr) return false;

  if (xSemaphoreTake(g_send_mu, portMAX_DELAY) != pdTRUE) return false;
  for (uint16_t i = 0; i < PSRAM_SEND_POOL_BLOCKS; i++) {
    if (!g_send_used[i]) {
      g_send_used[i] = true;
      *out_id = i;
      *out_ptr = send_blk(i);
      xSemaphoreGive(g_send_mu);
      return true;
    }
  }
  xSemaphoreGive(g_send_mu);
  return false;
}

void psram_send_release(uint16_t id) {
  if (id >= PSRAM_SEND_POOL_BLOCKS) return;
  if (xSemaphoreTake(g_send_mu, portMAX_DELAY) == pdTRUE) {
    g_send_used[id] = false;
    xSemaphoreGive(g_send_mu);
  }
}

uint8_t* psram_send_ptr(uint16_t id) {
  if (!g_send_pool || id >= PSRAM_SEND_POOL_BLOCKS) return nullptr;
  return send_blk(id);
}

bool psram_send_push(uint16_t id, uint32_t len, uint64_t ts, uint32_t slot) {
  if (!g_send_q || !g_send_pool) return false;
  if (id >= PSRAM_SEND_POOL_BLOCKS) return false;
  if (len == 0 || len > PSRAM_SEND_BLOCK_SIZE) {
    psram_send_release(id);
    return false;
  }

  // drop oldest if full
  if (uxQueueSpacesAvailable(g_send_q) == 0) {
    psram_send_item_t old;
    if (xQueueReceive(g_send_q, &old, 0) == pdTRUE) {
      psram_send_release(old.id);
      g_send_drop++;
    }
  }

  psram_send_item_t it = { id, len, ts, slot };
  if (xQueueSend(g_send_q, &it, 0) != pdTRUE) {
    psram_send_release(id);
    g_send_drop++;
    return false;
  }
  return true;
}

bool psram_send_pop(psram_send_item_t* out) {
  if (!g_send_q || !out) return false;
  return xQueueReceive(g_send_q, out, 0) == pdTRUE;
}

uint32_t psram_send_queued() {
  if (!g_send_q) return 0;
  return (uint32_t)uxQueueMessagesWaiting(g_send_q);
}

uint32_t psram_send_dropped() { return g_send_drop; }
