#include "test_mode.h"
#include "display.h"
#include <Arduino.h>

static int testPage = 0;
const int TOTAL_TEST_PAGES = 3;

void test_mode_init() {
  testPage = 0;
}

void test_mode_next() {
  testPage = (testPage + 1) % TOTAL_TEST_PAGES;
}

void test_mode_update() {
  display_clear();
  
  oled.setFont(u8g2_font_etl14thai_t);
  oled.setDrawColor(1);

  if (testPage == 0) {
    // Page 1: ตัวอย่างการซ้อนที่ซับซ้อน
    display_draw_thai_stacked(0, 20, "ทดสอบ: ที่ นี่ นี้น");
    display_draw_thai_stacked(0, 40, "สระล่าง: ปู่ ปู้ ปู๊ ปู๋");
    display_draw_thai_stacked(0, 60, "ตัวอย่ำง: ก่ำ น่ำ น้ำ");
  } 
  else if (testPage == 1) {
    // Page 2: ประโยคยาวๆ
    display_draw_thai_stacked(0, 15, "ท้องฟ้าแจ่มใสในวันนี้");
    display_draw_thai_stacked(0, 35, "กล้วยปิ้งใส่น้ำผึ้ง");
    display_draw_thai_stacked(0, 55, "เรารักภาษาไทยที่สุด");
  }
  else if (testPage == 2) {
    // Page 3: พยัญชนะครบชุด
    oled.setCursor(0, 15);
    oled.print("กขฃคฅฆงจฉชซฌญฎฏ");
    oled.setCursor(0, 35);
    oled.print("ฐฑฒณดตถทธนบปผฝพ");
    oled.setCursor(0, 55);
    oled.print("ฟภมยรลวศษสหฬอฮ");
  }

  display_send();
}
