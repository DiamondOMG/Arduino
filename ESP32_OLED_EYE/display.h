#pragma once

#include <U8g2lib.h>
#include <Wire.h>

// PIN DEFINITIONS
const int OLED_SDA = 22;
const int OLED_SCL = 23;

// I2C ADDRESS
const int OLED_I2C_ADDR = 0x3C; // Default I2C address for SH1106 displays

// DISPLAY CONSTANTS
static const int SCREEN_W = 128;
static const int SCREEN_H = 64;

// Use SH1106 based on previous project setup
// Mapping 'u8g2' to 'oled' for compatibility with copied logic
extern U8G2_SH1106_128X64_NONAME_F_HW_I2C oled;

void display_init();
void display_clear();
void display_send();
void display_show_wifi_status(const char* ssid, const char* status);

// Thai Text Utilities
uint16_t display_get_thai_unicode(const char **s);
void display_draw_thai_stacked(int x, int y, const char* text);
