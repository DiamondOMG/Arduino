#include <Arduino.h>

#define IR_RECEIVE_PIN 15
#define NO_LED_FEEDBACK_CODE   // ← ถ้าไม่อยากใช้ LED

#include <IRremote.hpp>

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("IR Receiver ready");

  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);
}

void loop() {
  if (IrReceiver.decode()) {
    IrReceiver.printIRResultShort(&Serial);
    IrReceiver.printIRSendUsage(&Serial);
    Serial.println();

    if (IrReceiver.decodedIRData.protocol == UNKNOWN) {
      IrReceiver.printIRResultRawFormatted(&Serial, true);
      Serial.println();
    }

    IrReceiver.resume();
  }
}
