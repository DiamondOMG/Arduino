#include "input.h"

static const unsigned long DEBOUNCE_MS = 50;

// Action Button State (D21)
static bool _actionPressed = false;
static bool _actionLast = HIGH;
static unsigned long _actionDebounce = 0;

// Mode Button State (RX2 / GPIO16)
static bool _modePressed = false;
static bool _modeLast = HIGH;
static unsigned long _modeDebounce = 0;

void input_init() {
  pinMode(BTN_ACTION_PIN, INPUT_PULLUP);
  pinMode(BTN_MODE_PIN, INPUT_PULLUP);
  
  // Initial read to avoid trigger on start
  _actionLast = digitalRead(BTN_ACTION_PIN);
  _modeLast = digitalRead(BTN_MODE_PIN);
}

void input_update() {
  _actionPressed = false;
  _modePressed = false;

  // ACTION (D21)
  bool curA = digitalRead(BTN_ACTION_PIN);
  if (_actionLast == HIGH && curA == LOW && (millis() - _actionDebounce > DEBOUNCE_MS)) {
    _actionPressed = true;
    _actionDebounce = millis();
    Serial.println("Input: Action Button Pressed (D21)");
  }
  _actionLast = curA;

  // MODE (RX2 / GPIO16)
  bool curM = digitalRead(BTN_MODE_PIN);
  if (_modeLast == HIGH && curM == LOW && (millis() - _modeDebounce > DEBOUNCE_MS)) {
    _modePressed = true;
    _modeDebounce = millis();
    Serial.println("Input: Mode Button Pressed (RX2)");
  }
  _modeLast = curM;
}

bool input_btn_action() { return _actionPressed; }
bool input_btn_mode()   { return _modePressed; }
