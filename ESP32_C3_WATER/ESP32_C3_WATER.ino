#include "config.h"
#include "net.h"
#include "pump.h"
#include <Arduino.h>

void goToSleep() {
  digitalWrite(LED_PIN, HIGH); // LED ดับ (active LOW)
  esp_sleep_enable_timer_wakeup(SLEEP_DURATION_US);
  // ESP32-C3 ใช้ GPIO wakeup แทน EXT0
  esp_deep_sleep_enable_gpio_wakeup(1ULL << BTN_PIN, ESP_GPIO_WAKEUP_GPIO_LOW);
  esp_deep_sleep_start();
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW); // LED ติด

  pinMode(BTN_PIN, INPUT_PULLUP);
  pumpSetup();

  //connectAndSyncNTP();

  // ถ้ากด BOOT ระหว่างทำงาน → sleep ทันที
  if (digitalRead(BTN_PIN) == LOW) {
    goToSleep();
  }

  runPump();
  goToSleep();
}

void loop() {
  // ไม่ใช้ loop เพราะ deep sleep reset ทุกครั้ง
}
