# Project Rules

## File Naming
- ชื่อไฟล์ธรรมดา ไม่มี prefix
  - ✅ `wifi.h` / `wifi.cpp`
  - ✅ `pump.h` / `pump.cpp`
- ไฟล์หลัก: `water.ino`

## Code Style
- ภาษา: C++ (Arduino framework)
- ตั้งชื่อตัวแปร/ฟังก์ชัน: `camelCase`
- ตั้งชื่อ constant: `UPPER_SNAKE_CASE`
- แต่ละ module แยกเป็น `.h` + `.cpp` คู่กัน
- `.h` ทุกไฟล์ใช้ `#pragma once` แทน `#ifndef` guard
- `.h` เก็บเฉพาะ pin definitions + config constants
- `.cpp` เก็บ logic จริง

## Module Structure
```
water.ino          # main loop + sleep logic
wifi.h / wifi.cpp  # WiFi connect + NTP sync
pump.h / pump.cpp  # pump control
config.h           # constants, pin definitions
```

## Hardware
- Board: ESP32-C3
- Pump driver: S8050 (NPN) + 1N4007 (flyback)
- Power: 2x AA → Step-up 5V
- Pump: 3W, 3-6V

## General
- ห้ามเขียนโค้ดโดยไม่มี project.md อ้างอิง
- ห้าม hardcode ค่าที่ควรเป็น constant ใน logic
- comment เฉพาะจุดที่ไม่ self-evident
