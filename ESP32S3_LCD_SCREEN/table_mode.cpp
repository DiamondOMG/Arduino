#include "table_mode.h"
#include "display.h"
#include "mqtt_client.h"
#include <Arduino.h>

static int scrollOffset = 0;
static const int ROW_HEIGHT = 26;  // ความสูงแต่ละแถว
static const int HEADER_H = 18;   // ความสูง Header
static int visibleRows = 0;

void table_mode_init() {
  scrollOffset = 0;
}

void table_mode_scroll_down() {
  int totalStores = mqtt_get_offline_count();
  if (totalStores <= visibleRows) {
    scrollOffset = 0;
  } else {
    scrollOffset++;
    if (scrollOffset > totalStores - visibleRows) {
      scrollOffset = 0; // วนกลับ
    }
  }
}

void table_mode_update() {
  sprite.clear();
  int w = sprite.width();

  StoreInfo* stores = mqtt_get_offline_stores();
  int total = mqtt_get_offline_count();
  visibleRows = (sprite.height() - HEADER_H - 14) / ROW_HEIGHT;

  // === Header ===
  sprite.fillRect(0, 0, w, HEADER_H, lcd.color565(40, 0, 0));
  sprite.setTextColor(lcd.color565(255, 80, 80));
  sprite.setTextSize(1);
  sprite.setCursor(4, 5);
  sprite.printf("OFFLINE: %d", total);

  // MQTT สถานะ (มุมขวาบน)
  uint16_t mqttCol = mqtt_is_connected()
    ? lcd.color565(0, 200, 0)
    : lcd.color565(200, 0, 0);
  sprite.fillCircle(w - 8, 9, 4, mqttCol);

  // === Table Rows ===
  int y = HEADER_H + 2;
  for (int i = 0; i < visibleRows && (i + scrollOffset) < total; i++) {
    StoreInfo& s = stores[i + scrollOffset];
    int rowY = y + i * ROW_HEIGHT;

    // เส้นแบ่งแถว
    sprite.drawFastHLine(0, rowY, w, lcd.color565(40, 40, 40));

    // ชื่อ Store (ตัดถ้ายาวเกิน)
    sprite.setTextColor(lcd.color565(220, 220, 220));
    sprite.setTextSize(1);
    sprite.setCursor(4, rowY + 3);

    char displayName[22];
    if (strlen(s.name) > 21) {
      strncpy(displayName, s.name, 21);
      displayName[21] = '\0';
    } else {
      strcpy(displayName, s.name);
    }
    sprite.print(displayName);

    // ชื่อยาว → บรรทัดที่ 2
    if (strlen(s.name) > 21) {
      sprite.setCursor(4, rowY + 12);
      sprite.print(s.name + 21);
    }

    // วงกลมแดง (Days Offline) - แสดงเฉพาะค่า > 0
    int circleY = rowY + 16;
    int cx = 4;

    if (s.offlineDays > 0) {
      sprite.fillCircle(cx + 5, circleY, 5, lcd.color565(255, 30, 30));
      sprite.setTextColor(0xFFFF);
      sprite.setCursor(cx + 3, circleY - 3);
      sprite.printf("%d", s.offlineDays);
      cx += 18;

      // Label
      sprite.setTextColor(lcd.color565(150, 150, 150));
      sprite.setCursor(cx, circleY - 3);
      sprite.print("d");
      cx += 12;
    }

    if (s.offlineHr > 0) {
      sprite.fillCircle(cx + 5, circleY, 5, lcd.color565(255, 220, 0));
      sprite.setTextColor(0x0000);
      sprite.setCursor(cx + 3, circleY - 3);
      sprite.printf("%d", s.offlineHr);
      cx += 18;

      sprite.setTextColor(lcd.color565(150, 150, 150));
      sprite.setCursor(cx, circleY - 3);
      sprite.print("h");
    }
  }

  // === Footer (Scroll indicator) ===
  if (total > visibleRows) {
    int page = scrollOffset / visibleRows + 1;
    int totalPages = (total + visibleRows - 1) / visibleRows;
    sprite.setTextColor(lcd.color565(80, 80, 80));
    sprite.setTextSize(1);
    char pageStr[10];
    sprintf(pageStr, "%d/%d", page, totalPages);
    int tw = strlen(pageStr) * 6;
    sprite.setCursor((w - tw) / 2, 150);
    sprite.print(pageStr);
  }

  if (total == 0) {
    sprite.setTextColor(lcd.color565(0, 200, 0));
    sprite.setTextSize(1);
    sprite.setCursor(15, 70);
    sprite.print("All Online!");
  }

  sprite.pushSprite(0, 0);
}
