#include "ir_io.h"

#include <IRremote.hpp>

#include "board_config.h"

static void printRaw(const char *label, const IrCommand &cmd) {
  Serial.print(label);
  Serial.print(" len=");
  Serial.print(cmd.len);
  Serial.print(" data=");
  for (uint8_t i = 0; i < cmd.len; ++i) {
    uint8_t v = cmd.data[i];
    if (v < 16) {
      Serial.print('0');
    }
    Serial.print(v, HEX);
    if (i + 1 < cmd.len) {
      Serial.print(' ');
    }
  }
  Serial.println();
}

static void printDecoded(const char *label, const IrCommand &cmd) {
  Serial.print(label);
  Serial.print(" proto=");
  Serial.print(cmd.protocol);
  Serial.print(" addr=0x");
  Serial.print(cmd.address, HEX);
  Serial.print(" cmd=0x");
  Serial.print(cmd.command, HEX);
  Serial.print(" bits=");
  Serial.println(cmd.bits);
}

void irInit() {
  IrReceiver.begin(IR_RECV_PIN, DISABLE_LED_FEEDBACK);
  IrSender.begin(IR_SEND_PIN, DISABLE_LED_FEEDBACK);
}

bool irReceive(IrCommand &out) {
  if (!IrReceiver.decode()) {
    return false;
  }

  const IRData &data = IrReceiver.decodedIRData;
  if (data.flags & IRDATA_FLAGS_IS_REPEAT) {
    IrReceiver.resume();
    return false;
  }

  if (data.protocol != UNKNOWN && data.protocol != PULSE_DISTANCE &&
      data.protocol != PULSE_WIDTH &&
      !(data.flags & IRDATA_FLAGS_WAS_OVERFLOW)) {
    out.type = IR_CMD_DECODED;
    out.protocol = static_cast<uint8_t>(data.protocol);
    out.bits = static_cast<uint8_t>(data.numberOfBits);
    out.flags = 0;
    out.address = data.address;
    out.command = data.command;
    out.len = 0;
    printDecoded("RXD:", out);
    IrReceiver.resume();
    return true;
  }

  const IRRawbufType *raw = IrReceiver.irparams.rawbuf;
  const uint16_t rawlen = data.rawlen;

  if (rawlen <= 1) {
    IrReceiver.resume();
    return false;
  }

  uint16_t copyLen = rawlen - 1;
  if (copyLen > RAW_MAX_LEN) {
    copyLen = RAW_MAX_LEN;
  }

  out.type = IR_CMD_RAW;
  out.protocol = 0;
  out.bits = 0;
  out.flags = 0;
  out.address = 0;
  out.command = 0;
  out.len = static_cast<uint8_t>(copyLen);
  for (uint16_t i = 0; i < copyLen; ++i) {
    uint16_t v = raw[i + 1];
    if (v > 255) {
      v = 255;
    }
    out.data[i] = static_cast<uint8_t>(v);
  }

  IrReceiver.resume();
  printRaw("RXR:", out);
  return true;
}

void irSend(const IrCommand &cmd) {
  if (cmd.type == IR_CMD_DECODED) {
    IRData data = {};
    data.protocol = static_cast<decode_type_t>(cmd.protocol);
    data.address = cmd.address;
    data.command = cmd.command;
    data.numberOfBits = cmd.bits;
    data.flags = 0;
    printDecoded("TXD:", cmd);
    IrSender.write(&data, 1);
    return;
  }
  if (cmd.type == IR_CMD_RAW && cmd.len > 0) {
    printRaw("TXR:", cmd);
    IrSender.sendRaw(cmd.data, cmd.len, IR_SEND_KHZ);
    delay(40);
    IrSender.sendRaw(cmd.data, cmd.len, IR_SEND_KHZ);
  }
}
