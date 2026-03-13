# Project Specifications: ESP32_OLED_EYE

## Hardware
- **Microcontroller**: ESP32 (30-pin)
- **Display**: OLED 1.3" (SH1106) I2C
  - **SDA**: GPIO 22
  - **SCL**: GPIO 23
  - **I2C Addr**: 0x3C
- **Input Buttons**:
  - **Action Button**: GPIO 21 (D21) - Pull-up
  - **Mode Button**: GPIO 16 (RX2) - Pull-up
- **Special Hardware Notes**:
  - GPIO 16 (RX2) ถูกใช้เป็น Mode Button ต้องระวังหากมีการใช้ Serial2
  - I2C Address ของ SH1106 ในโค้ดต้องคูณ 2 (0x3C * 2) สำหรับ U8g2 I2C Setup

## Libraries Used
- **U8g2**: สำหรับขับ OLED และแสดงผลภาษาไทย (ETL 14px)
- **WiFi**: Built-in ESP32 WiFi
- **PubSubClient**: สำหรับการเชื่อมต่อ MQTT
- **ArduinoJson**: (Planned) สำหรับจัดการข้อมูล Schedule
- **LittleFS**: (Planned) สำหรับเก็บข้อมูลตารางเวลาถาวรใน Flash

## Known Issues & Workarounds
- **U8g2 Compatibility**: 
  - `oled.getGlyphWidth(c)` ไม่พบในบางเวอร์ชั่นของไลบรารีสำหรับ SH1106 
  - **Workaround**: ใช้การเก็บค่าตำแหน่ง X ก่อนวาด `lastBaseX = curX` และใช้ค่า return จาก `oled.drawGlyph()` ในการเลื่อน cursor แทน

## Feature Status
- [x] Thai Text Stacking (รองรับสระบน-ล่าง-วรรณยุกต์)
- [x] Multi-mode Eye/Table
- [ ] Schedule persistence (LittleFS + MQTT JSON)
  - **Layout Plan**: 3 Rows total.
    - Row 1: Header (Current Time | Match Time)
    - Row 2-3: Title (Thai Stacked font, 2 lines max per item)
  - **Logic**: Use NTP for time, LittleFS for storage, Auto-delete expired items.
- [ ] NTP Time Sync (via WiFi)
