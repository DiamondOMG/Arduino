# ESP32-C3 Auto Plant Watering

## Overview
เครื่องรดน้ำต้นไม้อัตโนมัติ ใช้ deep sleep ประหยัดแบตเตอรี่ รดน้ำทุก 24 ชั่วโมง

## Hardware

| ชิ้นส่วน | รายละเอียด |
|---|---|
| MCU | ESP32-C3 Super Mini (V1601) |
| Power | 2x AA → Step-up DC (0.9-5V out) |
| Pump | 3W, 3-6V |
| Driver | S8050 (NPN Transistor) |
| Flyback | 1N4007 Diode |

## Pin Definitions

| Pin | ใช้งาน | หมายเหตุ |
|---|---|---|
| GPIO3 | PUMP_PIN | ขับ Base ของ S8050 |
| GPIO9 | BOOT_PIN | ปุ่ม BOOT บนบอด, active LOW |
| GPIO8 | LED_PIN | LED บนบอด, active LOW |

## Circuit
```
ESP32-C3 GPIO3
    │
   1kΩ
    │
  Base ── S8050
  (10kΩ pull-down → GND)
           │
        Collector
           │
         Pump (-)
           │
         Pump (+) ── 5V (Step-up)

1N4007: Cathode → 5V, Anode → Collector (parallel กับ Pump)
```

## Flow

```
Wake up (Reset / RTC alarm)
    │
LED ติด
    │
Connect WiFi (timeout 10s)
    │
    ├─ สำเร็จ → Sync NTP → disconnect WiFi
    └─ ไม่สำเร็จ → ข้ามไป
    │
เปิดปั๊ม 3 วินาที
    │
ปิดปั๊ม
    │
LED ดับ
    │
Deep Sleep 15 วินาที (เทส) / 24hr (production)
```

## ปุ่ม BOOT (GPIO9)
- กดขณะ sleep → wake up ทันที → ทำงานปกติ (รดน้ำ → sleep ใหม่)
- กดขณะทำงาน → หยุดทำงาน → เข้า sleep ทันที

## WiFi
- SSID: omgdigital_4064
- ใช้ NTP sync เวลาเท่านั้น
- NTP Server: `pool.ntp.org`
- Timezone: UTC+7 (GMT+7)
- Timeout: 10 วินาที ถ้าไม่ได้ก็ข้าม

## Config (config.h)

| Constant | ค่า (เทส) | ค่า (production) | หน่วย |
|---|---|---|---|
| PUMP_PIN | 3 | 3 | GPIO |
| BOOT_PIN | 9 | 9 | GPIO |
| LED_PIN | 8 | 8 | GPIO |
| PUMP_DURATION_MS | 3000 | 3000 | ms |
| SLEEP_DURATION_US | 15000000 | 86400000000 | µs |
| WIFI_TIMEOUT_MS | 10000 | 10000 | ms |
| NTP_SERVER | "pool.ntp.org" | "pool.ntp.org" | - |
| GMT_OFFSET_SEC | 25200 | 25200 | sec |

## File Structure
```
water.ino          # setup() + sleep logic
config.h           # pin + constants
wifi.h / wifi.cpp  # connectWifi(), syncNTP()
pump.h / pump.cpp  # runPump()
```
