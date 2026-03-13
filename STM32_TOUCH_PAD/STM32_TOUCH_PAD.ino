#include <Keypad.h>

const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = {PB11, PB10, PB1, PB0};
byte colPins[COLS] = {PA7, PA6, PA5, PA4};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

void setup() {
  Serial.begin(115200);
  Serial.println("Keypad OK, press keys...");
}

void loop() {
  char k = keypad.getKey();
  if (k) {
    Serial.print("Pressed: ");
    Serial.println(k);
  }
}
