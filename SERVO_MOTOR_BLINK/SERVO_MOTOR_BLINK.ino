#include <ESP32Servo.h>

#define SERVO_PIN 13
#define LED_PIN   12

Servo myservo;

// ---------- CONFIG ---------- //
const int servoDelay = 30;  // ความช้าต่อองศา (ms)

unsigned long lastServoTime = 0;
int servoPos = 0;
int servoDir = 1;  // +1 หมุนไป, -1 หมุนกลับ

// ---------- PATTERN LED ---------- //
// 11, 111, 11, 11, 1*
int pattern[] = {2, 3, 2, 2, 1};
int patternCount = 5;

int stepIndex = 0;       // กลุ่มที่กำลังเล่น
int blinkIndex = 0;      // ครั้งที่กำลังกระพริบในกลุ่ม
bool ledState = LOW;

unsigned long lastBlinkTime = 0;

void setup() {
  myservo.attach(SERVO_PIN);
  pinMode(LED_PIN, OUTPUT);
}

// ---------- TASK: SERVO NON-BLOCKING ---------- //
void updateServo() {
  unsigned long now = millis();
  if (now - lastServoTime >= servoDelay) {
    lastServoTime = now;

    servoPos += servoDir;

    if (servoPos >= 180) {
      servoPos = 180;
      servoDir = -1;
    }
    if (servoPos <= 0) {
      servoPos = 0;
      servoDir = 1;
    }

    myservo.write(servoPos);
  }
}

// ---------- TASK: LED PATTERN NON-BLOCKING ---------- //
void updateLED() {
  unsigned long now = millis();

  int countInGroup = pattern[stepIndex];   // จำนวนกระพริบในกลุ่มตอนนี้

  // เวลาความเร็วกระพริบ
  unsigned long blinkDelay = 200; // 0.2 วิ

  // เวลากลุ่มพัก
  unsigned long groupDelay = (stepIndex == patternCount - 1) ? 1000 : 500;
  // กลุ่มสุดท้ายพัก 1 วิ, ที่เหลือพัก 0.5 วิ

  if (blinkIndex < countInGroup) {
    // ช่วงกระพริบในกลุ่ม
    if (now - lastBlinkTime >= blinkDelay) {
      lastBlinkTime = now;

      ledState = !ledState;
      digitalWrite(LED_PIN, ledState);

      if (ledState == LOW) {
        blinkIndex++; // นับครั้งเมื่อ LED ดับ
      }
    }
  } else {
    // จบกลุ่ม → พักก่อนข้ามไปกลุ่มถัดไป
    if (now - lastBlinkTime >= groupDelay) {
      stepIndex++;
      if (stepIndex >= patternCount) stepIndex = 0;

      blinkIndex = 0;
      ledState = LOW;
      digitalWrite(LED_PIN, LOW);

      lastBlinkTime = now;
    }
  }
}

void loop() {
  updateServo();
  updateLED();
}
