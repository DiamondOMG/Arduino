#include "display.h"

// For SH1106 128x64 I2C display
// Set R2 for 180 degree rotation as requested
U8G2_SH1106_128X64_NONAME_F_HW_I2C oled(U8G2_R2, /* reset=*/ U8X8_PIN_NONE);  

void display_init() {
  Wire.setPins(OLED_SDA, OLED_SCL);
  Wire.begin();
  Wire.setTimeOut(100);

  oled.setI2CAddress(OLED_I2C_ADDR * 2); 
  oled.begin();
  oled.enableUTF8Print(); // Enable UTF8 support for Thai
  oled.setContrast(255);
}

void display_clear() {
  oled.clearBuffer();
}

void display_send() {
  oled.sendBuffer();
}

void display_show_wifi_status(const char* ssid, const char* status) {
  oled.clearBuffer();
  oled.drawFrame(0, 0, SCREEN_W, SCREEN_H);
  
  oled.setFont(u8g2_font_haxrcorp4089_tr);
  oled.drawStr(10, 15, "WIFI CONNECTION");
  oled.drawHLine(5, 20, SCREEN_W - 10);
  
  oled.setFont(u8g2_font_6x12_tr);
  oled.drawStr(10, 35, "SSID:");
  oled.drawStr(45, 35, ssid);
  
  oled.drawStr(10, 50, "Status:");
  oled.drawStr(55, 50, status);
  
  oled.sendBuffer();
}

// --- Thai Text Utilities ---

uint16_t display_get_thai_unicode(const char **s) {
  uint8_t c1 = (uint8_t)**s;
  if (c1 < 128) { (*s)++; return c1; }
  if ((c1 & 0xE0) == 0xC0) {
    uint8_t c2 = (uint8_t)(*s)[1];
    (*s) += 2;
    return ((c1 & 0x1F) << 6) | (c2 & 0x3F);
  }
  if ((c1 & 0xF0) == 0xE0) {
    uint8_t c2 = (uint8_t)(*s)[1];
    uint8_t c3 = (uint8_t)(*s)[2];
    (*s) += 3;
    return ((c1 & 0x0F) << 12) | ((c2 & 0x3F) << 6) | (c3 & 0x3F);
  }
  (*s)++; return 0;
}

static bool isThaiUpper(uint16_t c) { return (c == 0x0E31 || (c >= 0x0E34 && c <= 0x0E37) || c == 0x0E47 || c == 0x0E4D); }
static bool isThaiLower(uint16_t c) { return (c >= 0x0E38 && c <= 0x0E3A); }
static bool isThaiTone(uint16_t c) { return (c >= 0x0E48 && c <= 0x0E4C); }

void display_draw_thai_stacked(int x, int y, const char* text) {
  const char* p = text;
  int curX = x;
  int lastBaseX = x;
  bool hasUpper = false;

  while (*p) {
    uint16_t c = display_get_thai_unicode(&p);
    if (c == 0) break;

    if (isThaiUpper(c)) {
      oled.drawGlyph(lastBaseX, y, c);
      hasUpper = true;
    } 
    else if (isThaiLower(c)) {
      oled.drawGlyph(lastBaseX, y, c);
    } 
    else if (isThaiTone(c)) {
      int toneY = hasUpper ? y - 4 : y; 
      oled.drawGlyph(lastBaseX, toneY, c);
    } 
    else {
      // พยัญชนะหรือสระหน้า/หลัง: วาดปกติและเลื่อน X
      lastBaseX = curX; // จำตำแหน่ง X ของพยัญชนะตัวล่าสุดไว้สำหรับสระ/วรรณยุกต์
      curX += oled.drawGlyph(curX, y, c);
      hasUpper = false;
    }
  }
}
