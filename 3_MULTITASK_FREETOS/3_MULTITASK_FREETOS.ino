#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include "core2_task.h"

// ----------------------------------------------------
// Global timing variables
// ----------------------------------------------------
unsigned long previousHiTime = 0;
const long hiInterval = 3000;

unsigned long previousHelloTime = 0;
const long helloInterval = 5000;

unsigned long previousPrintTime = 0;
const long printInterval = 1000;

long counter = 0;

// ----------------------------------------------------
// Helper tasks running in loop()
// ----------------------------------------------------
void say_hi_every_3_sec() {
  if (millis() - previousHiTime >= hiInterval) {
    previousHiTime = millis();
    Serial.println(">>> Hi! (3-second task)");
  }
}

void say_hellop_every_5_sec() {
  if (millis() - previousHelloTime >= helloInterval) {
    previousHelloTime = millis();
    Serial.println(">>>>> Hello! (5-second task)");
  }
}

void print_count() {
  if (millis() - previousPrintTime >= printInterval) {
    previousPrintTime = millis();
    counter++;

    Serial.print("Count: ");
    Serial.println(counter);
  }
}

// ----------------------------------------------------
// Setup
// ----------------------------------------------------
void setup() {
  Serial.begin(115200);
  Serial.println("\n--- Final Multitasking Demo Started (Core1 + Core2) ---");

  // เรียกฟังก์ชันสร้าง Task ใน core2_task.cpp
  startCore2Task();
}

void loop() {
  say_hi_every_3_sec();
  say_hellop_every_5_sec();
  print_count();
}
