# STM32 F031 Water Pump

## Overview
ระบบรดน้ำอัตโนมัติ ใช้ STM32F031 ขับปั๊มน้ำ พร้อมระบบ Deep Sleep (Standby)
และ PVD (Programmable Voltage Detector) ป้องกันแรงดันตก

## Features
1. **Pump Control** – เปิดปั๊ม 5 วินาที แล้วปิด
2. **Standby Mode** – เข้า standby หลังรดน้ำเสร็จ (ประหยัดพลังงานสูงสุด)
3. **PVD** – ตรวจจับแรงดันตก → เข้า standby ทันทีเพื่อป้องกันวงจร

## Flow
1. เปลี่ยนแบต / กด Reset → MCU boot
2. Setup PVD monitoring
3. เปิดปั๊ม 5 วินาที
4. เข้า Standby ถาวร
5. (ถ้า PVD ตรวจจับแรงดันต่ำระหว่างทำงาน → ปิดปั๊ม → standby ทันที)
6. เปลี่ยนแบตใหม่ → กลับไปข้อ 1

## Pin Assignment
| Pin | Function    |
|-----|-------------|
| PA13| Pump Output (DIO/FT) |

## Constants
| Name             | Value            | Description                               |
|------------------|------------------|-------------------------------------------|
| PUMP_DURATION_MS | 5000             | ระยะเวลาเปิดปั๊ม (ms)                    |
| PVD_LEVEL        | PWR_PVDLEVEL_6   | ~2.6-2.9V (highest internal threshold)    |

## Module Structure
| Module               | Description           |
|----------------------|-----------------------|
| config.h             | Pin definitions + constants |
| pump_module.h/.cpp   | Pump control logic    |
| power_module.h/.cpp  | PVD + Standby mode    |

## Notes
- PVD ภายในรองรับสูงสุดประมาณ 2.6-2.9V
- ขา PA13 เป็นขา 5V Tolerant (ปลอดภัยกว่า PA0)
- **คำเตือน:** เนื่องจากใช้ขา DIO (PA13) หากอัปโหลดโค้ดครั้งหน้าไม่ได้ ให้กด Reset ค้างไว้ก่อนกด Upload
- ไม่ใช้ Wakeup pin — กด Reset หรือเปลี่ยนแบตเพื่อ restart
