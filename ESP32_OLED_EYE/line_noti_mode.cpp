#include "line_noti_mode.h"
#include "display.h"
#include <Arduino.h>

static String currentMessage = "";
static bool isActive = false;

void line_noti_init() {
    currentMessage = "";
    isActive = false;
}

void line_noti_set(const char* message) {
    currentMessage = String(message);
    isActive = true;
}

bool line_noti_is_active() {
    return isActive;
}

void line_noti_clear() {
    currentMessage = "";
    isActive = false;
}

const char* line_noti_get_message() {
    return currentMessage.c_str();
}

void line_noti_update() {
    display_clear();
    
    // Header
    oled.setFont(u8g2_font_haxrcorp4089_tr);
    oled.drawStr(0, 10, "LINE NOTIFICATION");
    oled.drawHLine(0, 12, 128);
    
    // Message Body (Thai Stacked)
    if (currentMessage.length() > 0) {
        oled.setFont(u8g2_font_etl14thai_t);
        // Drawing starting from Y=35 (middle of the remaining space)
        display_draw_thai_stacked(0, 35, currentMessage.c_str());
    } else {
        oled.setFont(u8g2_font_etl14thai_t);
        display_draw_thai_stacked(0, 35, "(ไม่มีข้อความ)");
    }

    display_send();
}
