#pragma once

#include <Arduino.h>

void ledsInit();
void ledsAllOff();
void ledsSetActive(uint8_t index);
void ledsBlinkActive(bool fast);
void ledsStartupAnimation();
