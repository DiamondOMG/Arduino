#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include "core1_task.h"
#include "wifi_module.h"
#include "camera_module.h"
#include "sdcard_module.h"
#include "time_module.h"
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
  Serial.println("\n--- Final Multitasking Demo Started (Core0 + Core1) ---");
  wifi_init();
  camera_init();
  sdcard_init();
  // เรียกฟังก์ชันสร้าง Task ใน core1_task.cpp
  startCore1Task();
  time_init();
  unsigned long long get_time = getUnixTimeFull();
  Serial.println(get_time);
}

void loop() {
  // say_hi_every_3_sec();
  // say_hellop_every_5_sec();
  // print_count();
}
