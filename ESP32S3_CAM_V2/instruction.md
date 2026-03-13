# ESP32S3-CAM-V2 Project Instructions

ไฟล์นี้ถูกสร้างขึ้นเพื่ออธิบายโครงสร้างโปรเจกต์และแนวทางการพัฒนา เพื่อให้การทำงานร่วมกับ AI และการดูแลโค้ดเป็นไปอย่างเป็นระบบ

> **Note:** Arduino IDE จะข้ามการพิจารณาไฟล์นามสกุล `.md` และ `.txt` ในโฟลเดอร์ Sketch ระหว่างการคอมไพล์ ดังนั้นสามารถเก็บไฟล์นี้ไว้ในโปรเจกต์ได้โดยตรง

---

## 1. Project Overview (คอร์คอนเซปต์)
โปรเจกต์นี้เป็นระบบกล้องวงจรปิด AI ที่ทำงานแบบขนาน (Asynchronous Pipeline) โดยแบ่งงานออกเป็น 2 คอร์หลัก:
- **Core 1 (Capture Core):** จัดการ PIR Sensor และดึงภาพจากกล้องลงมาพักที่ PSRAM (Buffer)
- **Core 0 (I/O & Network Core):** จัดการการเขียนข้อมูลลง SD Card และส่งข้อมูลขึ้น Server ผ่าน WiFi

โปรเจกต์นี้เน้นความน่าเชื่อถือโดยใช้ **SD Card เป็นตัวสำรองไฟล์หลัก** ก่อนที่จะส่งขึ้นระบบ Cloud เพื่อป้องกันข้อมูลสูญหายกรณี WiFi หลุด

---

## 2. Global Configuration (`board_config.h`)
**ห้าม** Hard-code ค่าคอนฟิก (เช่น ขา GPIO, WiFi SSID, URL, Buffer Size) ไว้ในไฟล์โมดูลเด็ดขาด 
ทุกอย่างที่ส่งผลต่อพฤติกรรมของรันไทม์ต้องถูกประกาศเป็น `#define` ไว้ใน `board_config.h` เท่านั้น ตัวอย่างเช่น:
- ขาพินของกล้อง และ SD Card
- ข้อมูลการเชื่อมต่อ WiFi และ API Endpoint
- ขนาด Buffer ใน PSRAM และโครงสร้างไฟล์ใน SD Card

---

## 3. Coding Style & Standard
เพื่อให้โค้ดมีความสม่ำเสมอ (Consistent) ให้ใช้แนวทางเดียวกับ `psram_module.h` และ `sdcard_module.cpp`:

### Header Files (`.h`)
- ใช้ `#pragma once` เพื่อป้องกัน Include ซ้ำ
- นิยามเฉพาะ Function Prototype และ Data Structures (struct, typedef)
- ใช้รูปแบบชื่อฟังก์ชันเป็น **snake_case** และขึ้นต้นด้วยชื่อโมดูล (เช่น `psram_init()`, `sdcard_read_slot(...)`)
- คอมเมนต์แบ่งกลุ่มฟังก์ชันให้ชัดเจน

### Implementation Files (`.cpp`)
- ต้อง Include Header ของตัวเองเป็นอันดับแรก
- ใช้ `static` สำหรับตัวแปรหรือฟังก์ชันที่ต้องการให้เป็น Private (Internal) ภายในไฟล์นั้น ๆ
- แบ่งโค้ดเป็นส่วน ๆ โดยใช้เส้นแบ่งคอมเมนต์ (เช่น `/* --- ... --- */`)
- มีการ Log ข้อมูลผ่าน `Serial.printf` เพื่อให้ง่ายต่อการ Debug ระหว่างการทำงานแบบ Multi-tasking

---

## 4. Folder Structure (Module Summary)
- `ESP32S3_CAM_V2.ino`: จุดเริ่มต้น (Entry point) สำหรับ Setup และเรียก Start Tasks
- `board_config.h`: จุดรวมศูนย์การตั้งค่าทั้งหมด
- `* _module.h / .cpp`: ไฟล์แยกตามหน้าที่ (Camera, SD, WiFi, PSRAM, Time, PIR)
- `core* _task.h / .cpp`: ลอจิกการทำงานหลักที่รันบนแต่ละคอร์ของ ESP32

---

## 5. แนะนำการเพิ่มฟีเจอร์ใหม่
1. หากต้องเพิ่ม Hardware ใหม่ ให้สร้างโมดูลแยก (`new_module.h/.cpp`)
2. ใส่การตั้งค่าพินใน `board_config.h`
3. เรียกฟังก์ชัน Init ใน `setup()` ของ `.ino`
4. ใส่ลอจิกการทำงานใน Core Task ที่เหมาะสม (Core 0 สำหรับงานช้า/Network, Core 1 สำหรับงานเร็ว/Real-time)
