#pragma once

#include <Arduino.h>

enum ButtonId : uint8_t {
  BTN_LEARN_0 = 0,
  BTN_LEARN_1,
  BTN_LEARN_2,
  BTN_LEARN_3,
  BTN_LEARN_4,
  BTN_LEARN_5,
  BTN_LEARN_6,
  BTN_CHANGE_REMOTE,
  BTN_TOGGLE_LEARNING,
  BTN_COUNT
};

void buttonsInit();
void buttonsPoll();
bool buttonPressed(ButtonId id);
