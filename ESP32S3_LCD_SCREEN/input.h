#pragma once
#include <Arduino.h>

#define BTN_ACTION_PIN 4  // GPIO4: เปลี่ยนอารมณ์ / เลื่อนตาราง
#define BTN_MODE_PIN   5  // GPIO5: สลับ Mode (Eye ↔ Table)

void input_init();
void input_update();
bool input_btn_action();  // GPIO4 ถูกกด
bool input_btn_mode();    // GPIO5 ถูกกด
