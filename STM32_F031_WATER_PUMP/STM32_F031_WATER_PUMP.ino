#include "config.h"
#include "pump_module.h"
#include "power_module.h"
#include <Arduino.h>

void setup() {
  pvdSetup();
  pumpSetup();
  runPump();
  enterStandby();
}

void loop() {
  // ไม่ใช้ loop เพราะ standby reset ทุกครั้ง
}
