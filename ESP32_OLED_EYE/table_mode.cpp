#include "table_mode.h"
#include "display.h"
#include "mqtt_client.h"
#include "wifi_module.h"
#include <Arduino.h>

static int scrollOffset = 0;
static const int ROW_HEIGHT = 17;
static const int HEADER_H = 12;   
static const int VISIBLE_ROWS = 3;

void table_mode_init() {
  scrollOffset = 0;
}

void table_mode_scroll_down() {
  int total = mqtt_get_offline_count();
  if (total <= VISIBLE_ROWS) {
    scrollOffset = 0;
  } else {
    // เลื่อนทีละ 3 (Page-based scrolling)
    scrollOffset += VISIBLE_ROWS;
    if (scrollOffset >= total) {
      scrollOffset = 0; // วนกลับไปหน้าแรก
    }
  }
}

void table_mode_update() {
  display_clear();
  
  int total = mqtt_get_offline_count();
  StoreInfo* stores = mqtt_get_offline_stores();

  // Header Section
  oled.setFont(u8g2_font_5x7_tr);
  
  // คำนวณหน้าปัจจุบันและหน้าทั้งหมด
  int currentPage = (scrollOffset / VISIBLE_ROWS) + 1;
  int totalPages = (total + VISIBLE_ROWS - 1) / VISIBLE_ROWS;
  if (totalPages == 0) totalPages = 1;

  // วาด Header: OFFLINE: <Total> <Page>/<TotalPages> <Time>
  char headerBuf[64];
  const char* timeStr = wifi_get_time_string();
  
  // จัดเรียงข้อความใน Header แบบกระจาย
  // ซ้ายสุด: OFFLINE: count
  oled.setCursor(0, 8);
  oled.printf("OFFLINE: %d", total);
  
  // ตรงกลาง: Page info (x/y)
  sprintf(headerBuf, "%d/%d", currentPage, totalPages);
  int tw_page = oled.getStrWidth(headerBuf);
  oled.drawStr((SCREEN_W - tw_page) / 2 + 10, 8, headerBuf); // ขยับมาขวานิดนึงจากกลางเป๊ะๆ เพื่อเลี่ยงทับ OFFLINE
  
  // ขวาสุด: Time
  int tw_time = oled.getStrWidth(timeStr);
  oled.drawStr(SCREEN_W - tw_time - 1, 8, timeStr);
  
  oled.drawHLine(0, HEADER_H, SCREEN_W);

  // Table rows
  int y = HEADER_H + 1;
  for (int i = 0; i < VISIBLE_ROWS && (i + scrollOffset) < total; i++) {
    StoreInfo& s = stores[i + scrollOffset];
    int rowY = y + i * ROW_HEIGHT;
    
    // คำนวณความกว้างและวาดไอคอนสถานะ (วาดจากขวามาซ้าย)
    int statusWidth = 0;
    char hStr[8] = "", dStr[8] = "";
    if (s.offlineHr > 0) {
      sprintf(hStr, "%d", s.offlineHr);
      statusWidth += oled.getStrWidth(hStr) + 10;
    }
    if (s.offlineDays > 0) {
      sprintf(dStr, "%d", s.offlineDays);
      statusWidth += oled.getStrWidth(dStr) + 10;
    }

    int curX = SCREEN_W - 2;
    oled.setFont(u8g2_font_5x7_tr);
    
    if (s.offlineHr > 0) {
      int iconX = curX - 4;
      int iconY = rowY + 6;
      oled.setDrawColor(1);
      oled.drawDisc(iconX, iconY, 3);
      oled.setDrawColor(0);
      oled.drawBox(iconX - 4, iconY - 4, 4, 9);
      oled.setDrawColor(1);
      curX -= 8;
      int tw = oled.getStrWidth(hStr);
      oled.setCursor(curX - tw, rowY + 9);
      oled.print(hStr);
      curX -= (tw + 3);
    }
    
    if (s.offlineDays > 0) {
      int iconX = curX - 4;
      int iconY = rowY + 6;
      oled.setDrawColor(1);
      oled.drawDisc(iconX, iconY, 3);
      curX -= 8;
      int tw = oled.getStrWidth(dStr);
      oled.setCursor(curX - tw, rowY + 9);
      oled.print(dStr);
      curX -= (tw + 3);
    }

    // ชื่อ Store (พื้นที่ที่เหลือ)
    int maxTextW = SCREEN_W - statusWidth - 5;
    
    if (oled.getStrWidth(s.name) > maxTextW) {
       char tempName[48];
       strcpy(tempName, s.name);
       
       int splitIdx = 0;
       char subStr[48];
       while (tempName[splitIdx] != '\0') {
         strncpy(subStr, tempName, splitIdx + 1);
         subStr[splitIdx + 1] = '\0';
         if (oled.getStrWidth(subStr) > maxTextW - 3) break;
         splitIdx++;
       }
       
       char line1[48], line2[48];
       strncpy(line1, tempName, splitIdx);
       line1[splitIdx] = '\0';
       strcpy(line2, tempName + splitIdx);
       
       oled.setCursor(1, rowY + 7);
       oled.print(line1);
       oled.setCursor(1, rowY + 15);
       oled.print(line2);
    } else {
       oled.setCursor(1, rowY + 9);
       oled.print(s.name);
    }
    
    // เส้นแบ่งแถว (ถ้าไม่ใช่แถวสุดท้ายที่มองเห็น)
    if (i < VISIBLE_ROWS - 1) {
      oled.drawHLine(0, rowY + ROW_HEIGHT - 1, SCREEN_W);
    }
  }

  display_send();
}
