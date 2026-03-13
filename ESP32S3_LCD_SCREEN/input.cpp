#include "input.h"

static const unsigned long DEBOUNCE_MS = 50;

// GPIO4
static bool _actionPressed = false;
static bool _actionLast = HIGH;
static unsigned long _actionDebounce = 0;

// GPIO5
static bool _modePressed = false;
static bool _modeLast = HIGH;
static unsigned long _modeDebounce = 0;

void input_init() {
  pinMode(BTN_ACTION_PIN, INPUT_PULLUP);
  pinMode(BTN_MODE_PIN, INPUT_PULLUP);
}

void input_update() {
  _actionPressed = false;
  _modePressed = false;

  // GPIO4
  bool cur4 = digitalRead(BTN_ACTION_PIN);
  if (_actionLast == HIGH && cur4 == LOW && (millis() - _actionDebounce > DEBOUNCE_MS)) {
    _actionPressed = true;
    _actionDebounce = millis();
  }
  _actionLast = cur4;

  // GPIO5
  bool cur5 = digitalRead(BTN_MODE_PIN);
  if (_modeLast == HIGH && cur5 == LOW && (millis() - _modeDebounce > DEBOUNCE_MS)) {
    _modePressed = true;
    _modeDebounce = millis();
  }
  _modeLast = cur5;
}

bool input_btn_action() { return _actionPressed; }
bool input_btn_mode()   { return _modePressed; }
