const int pirPin = 14;

void setup() {
  Serial.begin(115200);
  pinMode(pirPin, INPUT_PULLDOWN);
}

void loop() {
  Serial.println(digitalRead(pirPin));

  delay(500);
}