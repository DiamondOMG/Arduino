#include <Arduino.h>

#define IR_SEND_PIN 13

#include <IRremote.hpp>

void setup() {
  Serial.begin(115200);
  delay(500);

  IrSender.begin(IR_SEND_PIN);

  Serial.println("Sending CMD 0x0F...");
}

void loop() {

  IrSender.sendNEC(0x01, 0x0F, 0);

  Serial.println("Sent 0x0F");

  delay(1000);   // ปรับเร็วช้าได้
}
