#include "led_module.h"

// Array for easy iteration
const int LED_PINS[] = {LED_BLUE, LED_RED, LED_YELLOW, LED_GREEN, LED_WHITE};
const int NUM_LEDS = 5;

void initLeds() {
    for (int i = 0; i < NUM_LEDS; i++) {
        pinMode(LED_PINS[i], OUTPUT);
        digitalWrite(LED_PINS[i], LOW); // Start OFF
    }
}

void testLedSequence(int delayMs) {
    // Forward: Blue -> White
    for (int i = 0; i < NUM_LEDS; i++) {
        digitalWrite(LED_PINS[i], HIGH);
        delay(delayMs);
        digitalWrite(LED_PINS[i], LOW);
    }
    
    // Backward: Green -> Red (Skip White and Blue to avoid double blink at ends if looping, 
    // but for simple scan back: n-2 down to 1)
    for (int i = NUM_LEDS - 2; i > 0; i--) {
        digitalWrite(LED_PINS[i], HIGH);
        delay(delayMs);
        digitalWrite(LED_PINS[i], LOW);
    }
    
    // Note: This sequence does 1-2-3-4-5-4-3-2... (stops before 1 so next loop starts at 1)
    // If running once:
    // Blue, Red, Yellow, Green, White, Green, Yellow, Red.
}
