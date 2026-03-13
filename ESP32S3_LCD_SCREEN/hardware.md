# Hardware Specifications

## Microcontroller: ESP32-S3 (N16R8)
!!! ใช้ขา USB เท่านั้น ห้ามใช้ขา OTG
### Arduino IDE Settings:
- **Board:** ESP32S3 Dev Module
- **USB CDC On Boot:** Enabled
- **CPU Frequency:** 240MHz
- **Flash Mode:** QIO 80MHz
- **Flash Size:** 16MB (หรือ 8MB ตามบอร์ดจริง)
- **Partition:** Huge APP (3MB No OTA/1MB SPIFFS)
- **PSRAM:** OPI PSRAM
- **Upload Mode:** UART0 / Hardware CDC
- **Upload Speed:** 115200


## Display: 1.8" RGB TFT LCD
- **Driver IC:** ST7735S
- **Interface:** SPI
- **Color Order:** BGR (Set `rgb_order = true` in LGFX)

### Pinout:
- **GND:** Ground
- **VDD / VCC:** 3.3V
- **SCL:** SCLK (SPI Clock)
- **SDA:** MOSI (SPI Data)
- **RST:** Reset
- **DC:** Data/Command
- **CS:** Chip Select
- **BLK:** Backlight Control (3.3V or PWM)
