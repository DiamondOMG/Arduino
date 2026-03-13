#pragma once

#include <Arduino.h>

// Button Config - Pin Definitions
// Rows
#define BTN_ROW_0 PA4
#define BTN_ROW_1 PA5
#define BTN_ROW_2 PA6
#define BTN_ROW_3 PA7

// Columns
#define BTN_COL_0 PB0
#define BTN_COL_1 PB1
#define BTN_COL_2 PB10
#define BTN_COL_3 PB11

// Extra Buttons
#define BTN_EXTRA_1 PB12
#define BTN_EXTRA_2 PB13

void initButtons();
int scanKeypad();
void check_buttons();
