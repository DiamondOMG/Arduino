#ifndef SDCARD_MODULE_H
#define SDCARD_MODULE_H

#include <stddef.h>      // type size_t
#include "esp_camera.h"  // type camera_fb_t
// type ของ param ควร include ใน .h

bool sdcard_init();
bool sdcard_save_jpeg(const char* path, camera_fb_t* fb);
bool sdcard_find_next_file(char* outPath, size_t maxLen);
bool sdcard_delete(const char* path);

#endif // SDCARD_MODULE_H
