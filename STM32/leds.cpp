#include "leds.h"

#include "board_config.h"

static uint8_t g_active = 0;
static uint32_t g_lastBlink = 0;
static bool g_blinkState = false;

void ledsInit() {
  for (uint8_t i = 0; i < LED_COUNT; ++i) {
    pinMode(LED_PINS[i], OUTPUT);
    digitalWrite(LED_PINS[i], LOW);
  }
}

void ledsAllOff() {
  for (uint8_t i = 0; i < LED_COUNT; ++i) {
    digitalWrite(LED_PINS[i], LOW);
  }
}

void ledsSetActive(uint8_t index) {
  if (index >= LED_COUNT) {
    return;
  }
  g_active = index;
  ledsAllOff();
  digitalWrite(LED_PINS[g_active], HIGH);
}

void ledsBlinkActive(bool fast) {
  const uint16_t interval = fast ? LED_BLINK_FAST_MS : LED_BLINK_SLOW_MS;
  if (millis() - g_lastBlink < interval) {
    return;
  }
  g_lastBlink = millis();
  g_blinkState = !g_blinkState;
  if (g_blinkState) {
    ledsAllOff();
    digitalWrite(LED_PINS[g_active], HIGH);
  } else {
    digitalWrite(LED_PINS[g_active], LOW);
  }
}

void ledsStartupAnimation() {
  int8_t dir = 1;
  int8_t pos = 0;
  for (uint8_t step = 0; step < (LED_COUNT * 2 - 2); ++step) {
    ledsAllOff();
    digitalWrite(LED_PINS[pos], HIGH);
    delay(STARTUP_STEP_MS);
    pos += dir;
    if (pos == (int8_t)(LED_COUNT - 1) || pos == 0) {
      dir = -dir;
    }
  }
}
