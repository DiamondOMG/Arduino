# IR Learning Remote Control (STM32)

โปรเจครีโมทคอนโทรล IR ที่สามารถเรียนรู้สัญญาณจากรีโมตจริง  
บันทึกลง Flash memory และยิงสัญญาณแทนรีโมตเดิมได้  
รองรับหลายรีโมต หลายปุ่ม พร้อมแสดงสถานะด้วย LED

---

## Features
- รับสัญญาณ IR จากรีโมตจริง
- ส่งสัญญาณ IR ไปยังอุปกรณ์ (TV / Device)
- Learning mode สำหรับบันทึกสัญญาณ IR
- บันทึกข้อมูล IR ลงใน Flash memory (Flash storage)
- ส่งข้อมูล IR จาก Flash memory
- รองรับหลายรีโมต (เริ่มต้น 5 รีโมต)
- รีโมตละสูงสุด 16 ปุ่ม (Keypad 4x4)
- เปลี่ยนโหมด Learning / Send
- เปลี่ยน Remote profile
- แสดงสถานะการทำงานด้วย LED หลายสี

---

## Hardware
- MCU: STM32F031C6T6
- IR Receiver (38kHz demodulated)
- IR LED + Transistor driver
- ปุ่มกดแบบคงที่ 2 ปุ่ม
  - ปุ่มเปลี่ยนโหมด (Learning / Send)
  - ปุ่มเปลี่ยน Remote profile
- Matrix Keypad 4x4 (16 ปุ่ม)
- LED แสดงสถานะ 5 ดวง (5 สี)
  - แดง
  - ขาว
  - เหลือง
  - เขียว
  - น้ำเงิน

---

## Remote Configuration
- จำนวน Remote profile: 5
- จำนวนปุ่มต่อ Remote: 16 ปุ่ม
- รองรับการขยาย Remote เพิ่มในอนาคต
  - เช่น การรวมสี LED (แดง + ขาว = Remote ใหม่)

---

## IR Data Format
- เก็บข้อมูลแบบ **Decoded IR**
  - Protocol (เช่น NEC)
  - Address
  - Command
  - Number of bits
- ไม่บันทึก IR repeat frame (`Bits = 0`)
- ในอนาคตสามารถเพิ่ม Raw fallback สำหรับ protocol ที่ decode ไม่ได้

---

## LED Status
| สถานะ | LED |
|------|-----|
| Remote active | LED สีของ remote ติดค้าง |
| Learning mode | LED กระพริบช้า |
| รับ IR ได้แล้ว | LED กระพริบรัว |
| Error / Timeout | (reserved) |

---

## Operating Modes

### 1. Learning Mode
1. ผู้ใช้กดปุ่ม **เปลี่ยนโหมด → Learning**
2. LED ของ Remote ปัจจุบันกระพริบช้า
3. ระหว่าง Learning:
   - ไม่สามารถยิง IR ได้
4. ผู้ใช้กดยิง IR จากรีโมตจริงไปที่ IR receiver
5. เมื่อ STM32 รับ IR ได้:
   - LED กระพริบรัว
6. ผู้ใช้กดปุ่มบน Matrix Keypad (1–16)
7. STM32 บันทึกข้อมูล IR ลง Flash memory
8. LED กลับไปกระพริบช้า (รอการเรียนรู้ปุ่มถัดไป)
9. ผู้ใช้กดออกจาก Learning mode เพื่อสิ้นสุด

---

### 2. Send Mode
1. ผู้ใช้กดปุ่ม **เปลี่ยนโหมด → Send**
2. LED ของ Remote ปัจจุบันติดค้าง
3. เมื่อกดปุ่มบน Matrix Keypad:
   - STM32 อ่านข้อมูล IR จาก Flash
   - ยิงสัญญาณ IR ไปยังอุปกรณ์

---

## Button Behavior
- ปุ่มกดครั้งเดียว → ยิง IR 1 ครั้ง
- ปุ่มกดค้าง:
  - ส่ง IR repeat (เช่น NEC repeat)
- ปุ่ม Power:
  - ยิง IR หลัก + repeat ตาม behavior รีโมตจริง

---

## Timeout / Safety
- Learning mode:
  - ถ้าไม่รับ IR ภายในเวลาที่กำหนด → ออกอัตโนมัติ
  - ถ้ารับ IR แล้วไม่กด Keypad ภายในเวลาที่กำหนด → ยกเลิก
- เขียน Flash เฉพาะตอนบันทึกเท่านั้น (ลด wear)

---

## Flash Memory Layout (Concept)
- Header
  - Magic number
  - Version
- Remote profiles
  - Remote ID
  - 16 IR command entries
- Optional CRC / checksum

---

## Notes
- IR Receiver ต้องเป็นชนิด demodulated 38kHz
- IR LED ต้องขับผ่าน transistor
- หลีกเลี่ยงการเขียน Flash ระหว่างการรับ IR
- ออกแบบให้รองรับการขยาย Remote profile ในอนาคต
- Development: Antigravity IDE / Build & Upload: Arduino IDE (STM32duino)

---
