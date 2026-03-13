#include "eye_mode.h"
#include "display.h"
#include <Arduino.h>

static EyeEmotion emotion = EMOTION_NORMAL;

// --- Animation state ---
static float posX = 0, posY = 0;
static float targetX = 0, targetY = 0;
static unsigned long nextMoveTime = 0;
static unsigned long blinkStart = 0;
static bool isBlinking = false;
static unsigned long nextBlinkTime = 0;
static float sleepLevel = 0;
static bool sleepClosing = true;
static unsigned long sleepHoldTime = 0;

// --- Constants ---
static const int CY       = 65;   // ศูนย์กลางตาแนว Y
static const int SPACING  = 28;   // ระยะห่างตาจากกลางจอ
static const int BASE_W   = 24;
static const int BASE_H   = 40;
static const int BLINK_MS = 200;

static const char* NAMES[] = {
  "NORMAL", "HAPPY", "ANGRY", "CRAZY", "SLEEPY"
};

// ============================================
// Helper: คำนวณค่ากระพริบ (0=เปิด, 1=หลับ)
// ============================================
static float getBlinkAmount() {
  if (!isBlinking) return 0;
  unsigned long elapsed = millis() - blinkStart;
  if (elapsed >= (unsigned long)BLINK_MS) {
    isBlinking = false;
    return 0;
  }
  float t = (float)elapsed / BLINK_MS;
  return (t < 0.5f) ? (t * 2.0f) : ((1.0f - t) * 2.0f);
}

static void triggerBlink() {
  if (!isBlinking) {
    isBlinking = true;
    blinkStart = millis();
  }
}

// ============================================
// Helper: วาดดวงตา 1 ข้าง พร้อม blink
// ============================================
static void drawEyeRect(int ex, int ey, int w, int h, int r, uint16_t color, float blink) {
  int eyeH = max(4, (int)(h * (1.0f - blink)));
  int rr = min(r, eyeH / 2);
  sprite.fillRoundRect(ex - w / 2, ey - eyeH / 2, w, eyeH, rr, color);
}

// ============================================
// NORMAL: สีเหลือง, กรอกตาลื่นๆ, กระพริบอัตโนมัติ
// ============================================
static void drawNormal() {
  int cx = sprite.width() / 2;
  uint16_t color = lcd.color565(255, 230, 0);
  float easing = 0.12f;

  posX += (targetX - posX) * easing;
  posY += (targetY - posY) * easing;

  if (millis() > nextMoveTime) {
    targetX = random(-10, 11);
    targetY = random(-8, 9);
    nextMoveTime = millis() + random(800, 2500);
  }

  if (millis() > nextBlinkTime && !isBlinking) {
    triggerBlink();
    nextBlinkTime = millis() + random(2000, 5000);
  }

  float blink = getBlinkAmount();
  for (int i : {-1, 1}) {
    drawEyeRect(cx + i * SPACING + (int)posX, CY + (int)posY,
                BASE_W, BASE_H, 10, color, blink);
  }
}

// ============================================
// HAPPY: สีเขียว, ตาโค้งขึ้น ^_^, เด้งๆ
// ============================================
static void drawHappy() {
  int cx = sprite.width() / 2;
  uint16_t color = lcd.color565(0, 255, 100);

  float bounce = sin(millis() * 0.005f) * 3;
  int ey = CY + (int)bounce;

  for (int i : {-1, 1}) {
    int ex = cx + i * SPACING;
    // วาดวงกลม แล้วลบครึ่งล่างออก → ได้รูปโค้ง ^
    sprite.fillCircle(ex, ey + 5, 14, color);
    sprite.fillCircle(ex, ey + 14, 14, 0x0000);
  }
}

// ============================================
// ANGRY: สีแดง, ตาเฉียง, สั่นเบาๆ
// ============================================
static void drawAngry() {
  int cx = sprite.width() / 2;

  // สีแดงกระพือ (pulse)
  int pulse = 200 + sin(millis() * 0.01f) * 55;
  uint16_t color = lcd.color565(pulse, 20, 0);

  float shakeX = sin(millis() * 0.05f) * 2;
  float shakeY = cos(millis() * 0.07f) * 1;

  for (int i : {-1, 1}) {
    int ex = cx + i * SPACING + (int)shakeX;
    int ey = CY + (int)shakeY;

    // วาดตาพื้นฐาน
    sprite.fillRoundRect(ex - 11, ey - 16, 22, 32, 6, color);

    // ตัดมุมบนให้เฉียง → ตาดุ
    if (i == -1) { // ตาซ้าย: ตัดมุมขวาบน
      sprite.fillTriangle(ex - 12, ey - 17, ex + 12, ey - 17, ex + 12, ey - 4, 0x0000);
    } else {       // ตาขวา: ตัดมุมซ้ายบน
      sprite.fillTriangle(ex - 12, ey - 17, ex + 12, ey - 17, ex - 12, ey - 4, 0x0000);
    }
  }

  
}





// ============================================
// CRAZY: สีสุ่ม, สั่นหนัก, ขนาดเปลี่ยน
// ============================================
static void drawCrazy() {
  int cx = sprite.width() / 2;

  static uint16_t crazyColor = 0xFFFF;
  static int frame = 0;
  if (frame++ % 3 == 0) {
    crazyColor = lcd.color565(random(100, 256), random(100, 256), random(100, 256));
  }

  int shakeX = random(-5, 6);
  int shakeY = random(-5, 6);
  int sizeOff = (int)(sin(millis() * 0.02f) * 6);
  int w = BASE_W + sizeOff;
  int h = BASE_H + sizeOff;

  for (int i : {-1, 1}) {
    int ex = cx + i * (SPACING + random(-3, 4)) + shakeX;
    int ey = CY + shakeY;
    int r = min(10, min(w, h) / 2);
    sprite.fillRoundRect(ex - w / 2, ey - h / 2, w, h, r, crazyColor);
  }
}

// ============================================
// SLEEPY: สีฟ้าเข้ม, ค่อยๆ หลับ, ผงกหัว
// ============================================
static void drawSleepy() {
  int cx = sprite.width() / 2;
  uint16_t color = lcd.color565(100, 130, 200);

  if (sleepClosing) {
    sleepLevel += 0.008f;
    if (sleepLevel >= 1.0f) {
      sleepLevel = 1.0f;
      sleepClosing = false;
      sleepHoldTime = millis() + 1500;
    }
  } else {
    if (millis() > sleepHoldTime) {
      sleepLevel = 0.15f;
      sleepClosing = true;
    }
  }

  float drift = sin(millis() * 0.001f) * 2;
  int eyeH = max(4, (int)(BASE_H * (1.0f - sleepLevel)));
  int r = min(10, eyeH / 2);

  for (int i : {-1, 1}) {
    int ex = cx + i * SPACING;
    int ey = CY + (int)drift + (int)(sleepLevel * 5);
    sprite.fillRoundRect(ex - BASE_W / 2, ey - eyeH / 2, BASE_W, eyeH, r, color);
  }

  // วาด "z z z" ลอยขึ้นตอนหลับสนิท
  if (sleepLevel > 0.7f) {
    int zy = CY - 30 + (int)(sin(millis() * 0.003f) * 5);
    sprite.setTextColor(lcd.color565(80, 100, 160));
    sprite.setTextSize(1);
    sprite.setCursor(90, zy);
    sprite.print("z z");
  }
}

// ============================================
// API หลัก
// ============================================
void eye_mode_init() {
  nextBlinkTime = millis() + random(2000, 5000);
  nextMoveTime = millis() + 500;
  sleepHoldTime = millis();
}

void eye_mode_update() {
  sprite.clear();
  int cx = sprite.width() / 2;

  switch (emotion) {
    case EMOTION_NORMAL:  drawNormal();  break;
    case EMOTION_HAPPY:   drawHappy();   break;
    case EMOTION_ANGRY:   drawAngry();   break;
    case EMOTION_CRAZY:   drawCrazy();   break;
    case EMOTION_SLEEPY:  drawSleepy();  break;
    default: drawNormal(); break;
  }

  // แสดงชื่ออารมณ์ด้านล่างจอ
  const char* name = NAMES[(int)emotion];
  int tw = strlen(name) * 6;
  sprite.setTextColor(lcd.color565(100, 100, 100));
  sprite.setTextSize(1);
  sprite.setCursor((sprite.width() - tw) / 2, 148);
  sprite.print(name);

  sprite.pushSprite(0, 0);
}

void eye_mode_set_emotion(EyeEmotion e) {
  emotion = e;
  sleepLevel = 0;
  sleepClosing = true;
  sleepHoldTime = millis();
  isBlinking = false;
  posX = posY = 0;
  targetX = targetY = 0;
}

EyeEmotion eye_mode_get_emotion() {
  return emotion;
}

const char* eye_mode_emotion_name() {
  return NAMES[(int)emotion];
}
