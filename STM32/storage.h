#pragma once

#include <Arduino.h>

#include "board_config.h"
#include "ir_io.h"

void storageInit();
bool storageIsValid();
bool storageLoadCommand(uint8_t remoteIndex, uint8_t cmdIndex, IrCommand &out);
void storageSaveCommand(uint8_t remoteIndex, uint8_t cmdIndex, const IrCommand &cmd);
uint8_t storageLoadLastRemote();
void storageSaveLastRemote(uint8_t remoteIndex);
