#include <Arduino.h>

#define LED_PIN PC13   // ← ต้องมี _

void setup() {
  Serial.begin(115200);
  delay(500);

  Serial.println("STM32F031 board check: PC13 blink start");
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  Serial.println("LED ON (PC_13 LOW)");
  digitalWrite(LED_PIN, LOW);   // ส่วนใหญ่ PC13 = active LOW
  delay(500);

  Serial.println("LED OFF (PC_13 HIGH)");
  digitalWrite(LED_PIN, HIGH);
  delay(500);
}
