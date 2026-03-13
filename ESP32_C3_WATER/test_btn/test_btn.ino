#define BTN_PIN 9

void setup() {
  Serial.begin(115200);
  pinMode(BTN_PIN, INPUT_PULLUP);
  Serial.println("ready");
}

void loop() {
  if (digitalRead(BTN_PIN) == LOW) {
    Serial.println("BTN pressed");
    delay(300);
  }
}
