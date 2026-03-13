#pragma once

#include <Arduino.h>

// LED Config - Pin Definitions
#define LED_BLUE   PB7
#define LED_RED    PB8
#define LED_YELLOW PB9
#define LED_GREEN  PF6
#define LED_WHITE  PF7

void initLeds();
void testLedSequence(int delayMs);
