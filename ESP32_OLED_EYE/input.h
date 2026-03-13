#pragma once
#include <Arduino.h>

#define BTN_ACTION_PIN 21 // กดเปลี่ยนอารมณ์ / เลื่อนตาราง
#define BTN_MODE_PIN   16 // กดสลับโหมด Eye ↔ Table (เปลี่ยนเป็น RX2/GPIO16)

void input_init();
void input_update();
bool input_btn_action();
bool input_btn_mode();
