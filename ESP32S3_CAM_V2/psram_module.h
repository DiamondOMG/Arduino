#pragma once
#include <stdint.h>
#include <stdbool.h>

// ---------- CAP queue item ----------
typedef struct {
  uint16_t id;
  uint32_t len;
  uint64_t ts;
  uint32_t seq;
} psram_cap_item_t;

// ---------- SEND queue item ----------
typedef struct {
  uint16_t id;
  uint32_t len;
  uint64_t ts;
  uint32_t slot;
} psram_send_item_t;

// init ทั้งสอง pool
bool psram_init();

// ===== CAP API (camera -> psram -> SD) =====
bool psram_cap_acquire(uint16_t* out_id, uint8_t** out_ptr);
bool psram_cap_push(uint16_t id, uint32_t len, uint64_t ts, uint32_t seq);
bool psram_cap_pop(psram_cap_item_t* out);
uint8_t* psram_cap_ptr(uint16_t id);
void psram_cap_release(uint16_t id);

uint32_t psram_cap_queued();
uint32_t psram_cap_dropped();

// ===== SEND API (SD -> psram -> POST) =====
bool psram_send_acquire(uint16_t* out_id, uint8_t** out_ptr);
bool psram_send_push(uint16_t id, uint32_t len, uint64_t ts, uint32_t slot);
bool psram_send_pop(psram_send_item_t* out);
uint8_t* psram_send_ptr(uint16_t id);
void psram_send_release(uint16_t id);

uint32_t psram_send_queued();
uint32_t psram_send_dropped();
