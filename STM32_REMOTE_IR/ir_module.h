#pragma once
#include <Arduino.h>

void init_ir();
void read_ir();

// Low-level function: ส่งสัญญาณ NEC ตาม Address และ Command
void send_ir_nec(uint16_t address, uint8_t command);

// High-level function: แมปปุ่มจาก Keypad ไปยังคำสั่ง IR
void process_ir_action(int button_id);
// Test function: ส่งสัญญาณเปิดทุก 0.5 วินาที
void ir_send_test();
