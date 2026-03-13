#include <Arduino.h>
#include "ir_module.h"
#include "button_module.h"

void setup() {
  Serial.begin(115200);
  Serial.println("IR Remote & Button Test (F031C6T6)");
  
  init_ir();
  initButtons();
}

void loop() {
  ir_send_test();
}
