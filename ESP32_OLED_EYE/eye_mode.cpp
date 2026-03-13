#include "eye_mode.h"
#include "display.h"
#include "wifi_module.h"
#include <Arduino.h>

static EyeEmotion currentEmotion = EMOTION_NORMAL;
static unsigned long lastActionTime = 0;
static unsigned long tempEmotionStartTime = 0;
static bool isTempEmotionActive = false;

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

// --- Constants (128x64 OLED - No Header/Footer) ---
static const int CY       = 32;  
static const int SPACING  = 28;  // กว้างขึ้นเล็กน้อย
static const int BASE_W   = 26;  // ตาโตขึ้น
static const int BASE_H   = 42;  // ตาโตขึ้น
static const int BLINK_MS = 200;
static const unsigned long IDLE_ANGRY_MS = 3 * 3600 * 1000; // 3 ชั่วโมง

// ============================================
// Helper: วาดสี่เหลี่ยมโค้งมน (Rounded Box)
// ============================================
static void drawRoundedEye(int x, int y, int w, int h) {
    if (h <= 3) {
        // จังหวะปิดสนิท ให้เป็นเส้นตรงคมๆ ไม่ยืดมล
        oled.setDrawColor(1);
        oled.drawBox(x - w / 2, y - 1, w, 2); 
        return;
    }
    
    // รัศมีสัดส่วนตามความสูง (ไม่ให้เกิน 7 หรือ h/2)
    int r = min(7, h / 2);
    oled.setDrawColor(1);
    oled.drawRBox(x - w / 2, y - h / 2, w, h, r);
}

// เช็คสถานะพื้นฐานตามเวลา
static EyeEmotion getBaseEmotion() {
    int hr = wifi_get_hour();
    if (hr >= 18 || (hr >= 0 && hr < 8)) {
        return EMOTION_SLEEPY;
    }
    return EMOTION_NORMAL;
}

// ============================================
// Animation Logic (Smoothing)
// ============================================
static float getBlinkAmount() {
    if (!isBlinking) return 0;
    unsigned long elapsed = millis() - blinkStart;
    if (elapsed >= (unsigned long)BLINK_MS) {
        isBlinking = false;
        return 0;
    }
    
    // ใช้ Sin wave เพื่อให้จังหวะปิด-เปิด นุ่มนวลขึ้น (0.0 -> 1.0 -> 0.0)
    float t = (float)elapsed / BLINK_MS;
    return sin(t * PI); 
}

static void triggerBlink() {
    if (!isBlinking) {
        isBlinking = true;
        blinkStart = millis();
    }
}

// --- RENDERING MODES ---

static void drawNormal() {
    int cx = SCREEN_W / 2;
    float easing = 0.12f;
    posX += (targetX - posX) * easing;
    posY += (targetY - posY) * easing;
    if (millis() > nextMoveTime) {
        targetX = random(-8, 9);
        targetY = random(-5, 6);
        nextMoveTime = millis() + random(800, 2500);
    }
    if (millis() > nextBlinkTime && !isBlinking) {
        triggerBlink();
        nextBlinkTime = millis() + random(2000, 5000);
    }
    float blink = getBlinkAmount();
    int eyeH = (int)(BASE_H * (1.0f - blink));
    for (int i : {-1, 1}) {
        drawRoundedEye(cx + i * SPACING + (int)posX, CY + (int)posY, BASE_W, eyeH);
    }
}

static void drawHappy() {
    int cx = SCREEN_W / 2;
    float bounce = sin(millis() * 0.005f) * 3;
    int ey = CY + (int)bounce;
    for (int i : {-1, 1}) {
        int ex = cx + i * SPACING;
        oled.setDrawColor(1);
        oled.drawDisc(ex, ey + 8, 14); // ตาโค้งมนแบบยิ้ม
        oled.setDrawColor(0);
        oled.drawBox(ex - 15, ey + 10, 30, 20); // ตัดส่วนล่าง
        oled.setDrawColor(1);
    }
}

static void drawAngry() {
    int cx = SCREEN_W / 2;
    float shakeX = sin(millis() * 0.05f) * 1.5;
    for (int i : {-1, 1}) {
        int ex = cx + i * SPACING + (int)shakeX;
        int ey = CY;
        drawRoundedEye(ex, ey, 22, 32); 
        oled.setDrawColor(0);
        if (i == -1) // ตาซ้ายเฉียงลงขวา
            oled.drawTriangle(ex - 15, ey - 18, ex + 15, ey - 18, ex + 15, ey - 5);
        else // ตาขวาเฉียงลงซ้าย
            oled.drawTriangle(ex - 15, ey - 18, ex + 15, ey - 18, ex - 15, ey - 5);
        oled.setDrawColor(1);
    }
}

static void drawCrazy() {
    int cx = SCREEN_W / 2;
    int shakeX = random(-4, 5);
    int shakeY = random(-4, 5);
    int sizeOff = (int)(sin(millis() * 0.02f) * 4);
    int w = BASE_W + sizeOff;
    int h = BASE_H + sizeOff;
    for (int i : {-1, 1}) {
        int ex = cx + i * (SPACING + random(-3, 4)) + shakeX;
        int ey = CY + shakeY;
        drawRoundedEye(ex, ey, w, h);
    }
}

static void drawSleepy() {
    int cx = SCREEN_W / 2;
    if (sleepClosing) {
        sleepLevel += 0.008f;
        if (sleepLevel >= 1.0f) {
            sleepLevel = 1.0f;
            sleepClosing = false;
            sleepHoldTime = millis() + 1500;
        }
    } else {
        if (millis() > sleepHoldTime) {
            sleepLevel = 0.3f;
            sleepClosing = true;
        }
    }
    int eyeH = max(4, (int)(BASE_H * (1.0f - sleepLevel)));
    for (int i : {-1, 1}) {
        int ex = cx + i * SPACING;
        int ey = CY + (int)(sleepLevel * 6);
        drawRoundedEye(ex, ey, BASE_W, eyeH);
    }
}

// ============================================
// API หลัก
// ============================================

void eye_mode_init() {
    currentEmotion = getBaseEmotion();
    lastActionTime = millis();
    nextBlinkTime  = millis() + random(2000, 5000);
    nextMoveTime   = millis() + 500;
}

void eye_mode_update() {
    unsigned long now = millis();
    EyeEmotion base = getBaseEmotion();

    // 1. ตรวจสอบ Timeout ของอารมณ์ชั่วคราว (5 วินาที)
    if (isTempEmotionActive && (now - tempEmotionStartTime > 5000)) {
        currentEmotion = base;
        isTempEmotionActive = false;
        Serial.println("Eye: Temp emotion expired, back to base");
    }

    // 2. ตรวจสอบ Idle 3 ชม. -> สุ่มโกรธ
    if (!isTempEmotionActive && currentEmotion == base) {
        if (now - lastActionTime > IDLE_ANGRY_MS) {
            if (random(0, 100) < 30) { // สุ่ม 30% ที่จะโกรธ
                currentEmotion = EMOTION_ANGRY;
                Serial.println("Eye: Idle for 3h, feeling ANGRY");
            }
            lastActionTime = now; // Reset timer ไม่ว่าจะโกรธหรือไม่
        }
    }

    display_clear();
    switch (currentEmotion) {
        case EMOTION_NORMAL:  drawNormal();  break;
        case EMOTION_HAPPY:   drawHappy();   break;
        case EMOTION_ANGRY:   drawAngry();   break;
        case EMOTION_CRAZY:   drawCrazy();   break;
        case EMOTION_SLEEPY:  drawSleepy();  break;
        default: drawNormal(); break;
    }
    display_send();
}

// Logic พิเศษเมื่อมีการกดปุ่ม Action
void eye_mode_on_action() {
    unsigned long now = millis();
    lastActionTime = now;
    EyeEmotion base = getBaseEmotion();

    if (currentEmotion == EMOTION_ANGRY) {
        // ถ้าโกรธอยู่ -> กดแล้ว HAPPY 5 วิ
        currentEmotion = EMOTION_HAPPY;
        isTempEmotionActive = true;
        tempEmotionStartTime = now;
        Serial.println("Eye: Angry calmed to HAPPY");
    } else {
        // วน: Normal (base) -> Crazy -> Happy -> (back to base in 5s)
        if (currentEmotion == base) {
            currentEmotion = EMOTION_CRAZY;
        } else if (currentEmotion == EMOTION_CRAZY) {
            currentEmotion = EMOTION_HAPPY;
        } else if (currentEmotion == EMOTION_HAPPY) {
            currentEmotion = base;
            isTempEmotionActive = false;
            return;
        } else {
            currentEmotion = EMOTION_CRAZY;
        }
        
        isTempEmotionActive = true;
        tempEmotionStartTime = now;
        Serial.println("Eye: Cycle emotion...");
    }
}

void eye_mode_set_emotion(EyeEmotion e) {
    currentEmotion = e;
    lastActionTime = millis();
    if (e != getBaseEmotion()) {
        isTempEmotionActive = true;
        tempEmotionStartTime = millis();
    } else {
        isTempEmotionActive = false;
    }
}

EyeEmotion eye_mode_get_emotion() {
    return currentEmotion;
}

const char* eye_mode_emotion_name() {
    static const char* NAMES[] = {"NORMAL", "HAPPY", "ANGRY", "CRAZY", "SLEEPY"};
    return NAMES[(int)currentEmotion];
}
