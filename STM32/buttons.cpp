#include "buttons.h"

#include "board_config.h"

struct ButtonState {
  uint8_t pin;
  bool stable;
  bool lastRead;
  uint32_t lastChangeMs;
  bool pressedEdge;
};

static ButtonState g_buttons[BTN_COUNT];

static bool readPin(uint8_t pin) {
  bool raw = digitalRead(pin);
  if (BUTTON_ACTIVE_LOW) {
    raw = !raw;
  }
  return raw;
}

void buttonsInit() {
  uint8_t idx = 0;
  for (uint8_t i = 0; i < LEARN_BUTTON_COUNT; ++i) {
    g_buttons[idx++].pin = LEARN_BUTTON_PINS[i];
  }
  g_buttons[idx++].pin = BTN_CHANGE_REMOTE_PIN;
  g_buttons[idx++].pin = BTN_TOGGLE_LEARNING_PIN;

  for (uint8_t i = 0; i < BTN_COUNT; ++i) {
    if (BUTTON_USE_PULLUP) {
      pinMode(g_buttons[i].pin, INPUT_PULLUP);
    } else {
      pinMode(g_buttons[i].pin, INPUT);
    }
    g_buttons[i].stable = false;
    g_buttons[i].lastRead = false;
    g_buttons[i].lastChangeMs = 0;
    g_buttons[i].pressedEdge = false;
  }
}

void buttonsPoll() {
  const uint32_t now = millis();
  for (uint8_t i = 0; i < BTN_COUNT; ++i) {
    bool raw = readPin(g_buttons[i].pin);
    if (raw != g_buttons[i].lastRead) {
      g_buttons[i].lastRead = raw;
      g_buttons[i].lastChangeMs = now;
    }
    if ((now - g_buttons[i].lastChangeMs) >= BUTTON_DEBOUNCE_MS) {
      if (g_buttons[i].stable != g_buttons[i].lastRead) {
        bool prev = g_buttons[i].stable;
        g_buttons[i].stable = g_buttons[i].lastRead;
        g_buttons[i].pressedEdge = (!prev && g_buttons[i].stable);
      } else {
        g_buttons[i].pressedEdge = false;
      }
    } else {
      g_buttons[i].pressedEdge = false;
    }
  }
}

bool buttonPressed(ButtonId id) {
  if (id >= BTN_COUNT) {
    return false;
  }
  return g_buttons[id].pressedEdge;
}
