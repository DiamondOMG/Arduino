#ifndef SDCARD_MODULE_H
#define SDCARD_MODULE_H

#include <stddef.h>
#include "esp_camera.h"

bool sdcard_init();

/* preallocate */
bool sdcard_prepare_capture_file();

bool sdcard_test_read_slot(uint32_t index);

/* write jpeg into slot */
bool sdcard_write_slot(camera_fb_t* fb, uint32_t* outIndex);

bool sdcard_read_slot_to_buffer(uint32_t index,
                                uint8_t* out_buf,
                                uint32_t out_buf_size,
                                uint32_t* out_len,
                                uint64_t* out_ts);

uint32_t sdcard_get_write_slot_index();


#endif
