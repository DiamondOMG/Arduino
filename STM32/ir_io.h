#pragma once

#include <Arduino.h>

#include "board_config.h"

enum IrCmdType : uint8_t {
  IR_CMD_DECODED = 0,
  IR_CMD_RAW = 1
};

struct IrCommand {
  uint8_t type;
  uint8_t protocol;
  uint8_t bits;
  uint8_t flags;
  uint16_t address;
  uint16_t command;
  uint8_t len;
  uint8_t data[RAW_MAX_LEN];
};

void irInit();
bool irReceive(IrCommand &out);
void irSend(const IrCommand &cmd);
