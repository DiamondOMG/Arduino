#ifndef PIR_SENSOR_MODULE_H
#define PIR_SENSOR_MODULE_H

#include <Arduino.h> // ใส่ไว้เพื่อให้รู้จัก bool และฟังก์ชันของ Arduino

// ประกาศฟังก์ชันให้ไฟล์อื่นรู้จัก
void pir_init();
bool detect_pir_sensor();

#endif