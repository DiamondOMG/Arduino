#pragma once

#include <Arduino.h>

// Button Config - Pin Definitions
// Rows
#define BTN_ROW_0 PB3
#define BTN_ROW_1 PB4
#define BTN_ROW_2 PB5
#define BTN_ROW_3 PB6

// Columns
#define BTN_COL_0 PB7
#define BTN_COL_1 PB8
#define BTN_COL_2 PB9
#define BTN_COL_3 PF6

// Extra Buttons
#define BTN_EXTRA_1 PB12 // Mode toggle
#define BTN_EXTRA_2 PB13 // Profile change (down)
#define BTN_EXTRA_3 PB14 // Profile change (up)

void initButtons();
void check_buttons();

// Returns one-shot stable press event (0 = none).
int take_button_pressed_event();

// Returns one-shot stable release event (0 = none).
int take_button_released_event();

// Returns currently pressed stable button (0 = none).
int get_stable_pressed_button();
