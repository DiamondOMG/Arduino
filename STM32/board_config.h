#pragma once

#include <Arduino.h>

// Board-wide configuration and pin assignments.

// IRremote compile-time config (must be before including IRremote.hpp)
#define RAW_BUFFER_LENGTH 80
#define NO_LED_FEEDBACK_CODE

// IR pins
static const uint8_t IR_RECV_PIN = PC13;
static const uint8_t IR_SEND_PIN = PB6;

// LED pins (5 remotes)
static const uint8_t LED_PINS[] = {PB7, PB8, PB9, PF6, PF7};
static const uint8_t LED_COUNT = sizeof(LED_PINS) / sizeof(LED_PINS[0]);

// Button pins
// 7 learnable command buttons
static const uint8_t LEARN_BUTTON_PINS[] = {PA5, PA6, PB0, PB1, PB10, PB4,
                                            PA12};
static const uint8_t LEARN_BUTTON_COUNT =
    sizeof(LEARN_BUTTON_PINS) / sizeof(LEARN_BUTTON_PINS[0]);

// 2 fixed buttons
static const uint8_t BTN_CHANGE_REMOTE_PIN = PA10;
static const uint8_t BTN_TOGGLE_LEARNING_PIN = PB15;

// Button behavior
static const bool BUTTON_ACTIVE_LOW = true;
static const bool BUTTON_USE_PULLUP = true;
static const uint16_t BUTTON_DEBOUNCE_MS = 30;

// Timing
static const uint16_t LED_BLINK_SLOW_MS = 1000;
static const uint16_t LED_BLINK_FAST_MS = 300;
static const uint16_t STARTUP_STEP_MS = 150;
static const uint16_t LEARNING_TIMEOUT_MS = 10000;

// Remote/command counts
static const uint8_t REMOTE_COUNT = 5;
static const uint8_t COMMAND_COUNT = 7;

// IR raw storage
static const uint8_t IR_SEND_KHZ = 38;
static const uint16_t RAW_MAX_LEN = 80;

// EEPROM layout
static const uint16_t EEPROM_MAGIC = 0xBEE1;
static const uint16_t EEPROM_HEADER_BYTES = 4;

// Flash storage (STM32F031C6: 32 KB flash, 1 KB page)
static const uint32_t FLASH_TOTAL_BYTES = 32UL * 1024UL;
