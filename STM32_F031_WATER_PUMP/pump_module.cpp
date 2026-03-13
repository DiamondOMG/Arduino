#include "pump_module.h"
#include "config.h"
#include <Arduino.h>

void pumpSetup() {
  pinMode(PUMP_PIN, OUTPUT);
  digitalWrite(PUMP_PIN, LOW);
}

void runPump() {
  digitalWrite(PUMP_PIN, HIGH);
  delay(PUMP_DURATION_MS);
  digitalWrite(PUMP_PIN, LOW);
}
