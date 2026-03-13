#pragma once
#include <stdint.h>
#include <stddef.h>

void wifi_init();

// ส่ง binary JPEG ขึ้น server
// filename ต้องเป็น "<name>.jpg"
bool up_load_binary(const uint8_t* data, size_t len, const char* filename);

