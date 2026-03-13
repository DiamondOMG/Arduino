#include <Arduino.h>

#define IR_SEND_PIN 13
#define BUTTON_PIN  23
#define LED_PIN     2

#include <IRremote.hpp>

uint8_t cmd = 0x00;
bool prevPressed = false;

void setup() {
  Serial.begin(115200);

  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);

  IrSender.begin(IR_SEND_PIN);

  Serial.println("READY - touch GPIO23 to GND");
}

void loop() {

  bool pressed = (digitalRead(BUTTON_PIN) == LOW);

  // ตรวจ edge แบบง่าย
  if (pressed && !prevPressed) {

    digitalWrite(LED_PIN, HIGH);

    Serial.print("SEND CMD: 0x");
    if (cmd < 16) Serial.print("0");
    Serial.println(cmd, HEX);

    IrSender.sendNEC(0x01, cmd, 0);

    cmd++;

    delay(200); // กันเด้ง
    digitalWrite(LED_PIN, LOW);
  }

  prevPressed = pressed;
}
