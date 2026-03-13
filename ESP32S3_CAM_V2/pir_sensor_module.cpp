#include "pir_sensor_module.h"
#include "board_config.h"
#include <Arduino.h>

void pir_init() {
    pinMode(PIR_GPIO_NUM, INPUT_PULLDOWN);
}

bool detect_pir_sensor() {
    // อ่านค่าจาก Sensor (HIGH คือตรวจเจอ)
    return digitalRead(PIR_GPIO_NUM) == HIGH;
}