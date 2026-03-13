#pragma once // ใช้แทน #ifndef CAMERA_MODULE_H จุดประสงค์เดียวกัน ป้องกันการ include ซ้ำ
#include "esp_camera.h"

bool camera_init();
camera_fb_t* camera_capture();
void camera_release(camera_fb_t* fb);