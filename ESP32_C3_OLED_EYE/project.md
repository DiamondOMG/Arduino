# ESP32_C3_OLED_EYE — Project Document

## Overview
โปรเจคแสดง **Eye Animation** บนจอ OLED 1.3" ผ่าน ESP32-C3 Mini  
เป็นโปรเจคน้องของ [ESP32S3_LCD_SCREEN](../ESP32S3_LCD_SCREEN/) — ใช้คนละบอร์ด คนละจอ ฟีเจอร์น้อยกว่า  
**Phase แรก: แสดงตา animation เท่านั้น** (ยังไม่มี WiFi / MQTT / Table Mode)

---

## Hardware

### Microcontroller: ESP32-C3 Mini
#### Arduino IDE Settings:
- **Board:** ESP32C3 Dev Module
- **USB CDC On Boot:** Enabled
- **CPU Frequency:** 160MHz
- **Flash Size:** 4MB (default)
- **Partition:** Default 4MB with spiffs
- **Upload Speed:** 115200

### Display: 1.3" OLED (Monochrome White)
- **Driver IC:** SH1106
- **Interface:** I2C
- **Resolution:** 128 × 64
- **Color:** White only (monochrome)
- **I2C Address:** 0x3C

### Pinout

| Function | GPIO |
|----------|------|
| SCL      | 9    |
| SDA      | 8    |
| BTN      | 2    |

---

## Features (Phase 1 — Eye Animation Only)

### Eye Emotions (5 แบบ)
| Emotion  | ลักษณะ                            |
|----------|-----------------------------------|
| NORMAL   | กรอกตาไปมา + กระพริบอัตโนมัติ      |
| HAPPY    | ตาโค้งขึ้น ^_^ + เด้งๆ             |
| ANGRY    | ตาเฉียงดุ + สั่นเบาๆ              |
| CRAZY    | สั่นหนัก + ขนาดเปลี่ยน            |
| SLEEPY   | ค่อยๆ หลับ + ผงกหัว + z z z       |

### Input
- **GPIO 6 (Button):** กดเปลี่ยน Emotion วนลูป (NORMAL → HAPPY → ANGRY → CRAZY → SLEEPY → NORMAL ...)

---

## Module Structure

```
ESP32_C3_OLED_EYE/
├── ESP32_C3_OLED_EYE.ino   ← ไฟล์หลัก (setup/loop)
├── display.h                ← LovyanGFX config สำหรับ SH1106 I2C
├── display.cpp              ← display_init()
├── eye_mode.h               ← EyeEmotion enum + API
├── eye_mode.cpp             ← logic วาดตาทั้ง 5 emotion
├── project.md               ← เอกสารโปรเจค (ไฟล์นี้)
└── rule.md                  ← กฎการเขียนโค้ด
```

---

## Library Dependencies
- **U8g2** (by olikraus) — รองรับ SH1106 I2C + ESP32-C3 RISC-V เต็มที่

---

## Notes
- จอ OLED เป็น monochrome → ไม่มีสี ใช้ขาว/ดำเท่านั้น
- ตาออกแบบสำหรับ 128×64 → ขนาดเล็กกว่าโปรเจคพี่ (128×160)
- ใช้ U8g2 full-frame buffer (`_F_`) → วาดทั้งหมดใน buffer แล้วส่งทีเดียว (แทน Sprite ของ LovyanGFX)
- ใช้ LovyanGFX ไม่ได้บน ESP32-C3 เพราะ RISC-V GPIO struct ต่างจาก Xtensa (ESP32-S3)
