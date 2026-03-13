#pragma once
#include <stdint.h>
#include <stdbool.h>

// item ที่ส่งข้าม core ผ่าน queue
typedef struct {
  uint16_t id;     // block id
  uint32_t len;    // jpeg bytes
  uint64_t ts;     // timestamp (optional)
  uint32_t seq;    // running counter (optional)
} psram_item_t;

bool psram_init();

// core1: ขอ block ว่างเพื่อ copy jpeg
bool psram_acquire(uint16_t* out_id, uint8_t** out_ptr);

// core1: หลัง copy เสร็จ push เข้าคิว (คิวเต็ม => drop oldest)
bool psram_push(uint16_t id, uint32_t len, uint64_t ts, uint32_t seq);

// core0: ดึง item จากคิว
bool psram_pop(psram_item_t* out);

// core0: แปลง id เป็น pointer เพื่ออ่านข้อมูล jpeg
uint8_t* psram_ptr(uint16_t id);

// core0: ใช้เสร็จคืน block
void psram_release(uint16_t id);

// debug
uint32_t psram_dropped();
uint32_t psram_free();
uint32_t psram_queued();
