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


#endif
