#include <Arduino.h>

#define IR_SEND_PIN 13
#define IR_RECV_PIN 15

#include <IRremote.hpp>

void setup() 
  Serial.begin(115200);
  delay(500);

  // เริ่ม receiver
  IrReceiver.begin(IR_RECV_PIN);

  // เริ่ม sender
  IrSender.begin(IR_SEND_PIN);

  Serial.println("IR loopback test start");
}

void loop() {

  // ===== ยิง =====
  IrSender.sendNEC(0x01, 0x11, 0);
  delay(50);

  // ===== รับ =====
  if (IrReceiver.decode()) {

    if (IrReceiver.decodedIRData.numberOfBits > 0) {

      Serial.print("RX Protocol: ");
      Serial.print(getProtocolString(IrReceiver.decodedIRData.protocol));

      Serial.print(" | Addr: 0x");
      Serial.print(IrReceiver.decodedIRData.address, HEX);

      Serial.print(" | Cmd: 0x");
      Serial.println(IrReceiver.decodedIRData.command, HEX);
    }

    IrReceiver.resume();
  }

  delay(200);
}
