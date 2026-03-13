#include "schedule_mode.h"
#include "display.h"
#include "wifi_module.h"
#include <Arduino.h>
#include <vector>
#include <LittleFS.h>
#include <ArduinoJson.h>

struct ScheduleItem {
    String datetime;
    String title;
    bool alerted; 
};

static std::vector<ScheduleItem> schedules;
static int currentIndex = 0;
const char* SCH_FILE = "/schedules.json";

// --- File Storage Logic ---

void saveSchedules() {
    File file = LittleFS.open(SCH_FILE, "w");
    if (!file) {
        Serial.println("FS: Failed to open file for writing");
        return;
    }

    StaticJsonDocument<2048> doc;
    JsonArray arr = doc.to<JsonArray>();
    for (const auto& item : schedules) {
        JsonObject obj = arr.createNestedObject();
        obj["dt"] = item.datetime;
        obj["tt"] = item.title;
    }

    if (serializeJson(doc, file) == 0) {
        Serial.println("FS: Failed to write to file");
    }
    file.close();
}

void loadSchedules() {
    if (!LittleFS.exists(SCH_FILE)) return;
    File file = LittleFS.open(SCH_FILE, "r");
    if (!file) return;

    StaticJsonDocument<2048> doc;
    DeserializationError error = deserializeJson(doc, file);
    if (error) {
        Serial.println("FS: Load parse failed");
        file.close();
        return;
    }

    schedules.clear();
    JsonArray arr = doc.as<JsonArray>();
    for (JsonObject obj : arr) {
        schedules.push_back({obj["dt"].as<String>(), obj["tt"].as<String>(), false});
    }
    file.close();
    Serial.printf("FS: Loaded %d schedules\n", schedules.size());
}

// --- API ---

void schedule_mode_init() {
    currentIndex = 0;
    if (!LittleFS.begin(true)) {
        Serial.println("FS: LittleFS Mount Failed");
        return;
    }
    loadSchedules();
}

void schedule_mode_next() {
    if (schedules.size() > 0) {
        currentIndex = (currentIndex + 1) % schedules.size();
    }
}

bool schedule_mode_check_alert() {
    String nowISO = wifi_get_iso_string();
    if (nowISO == "") return false;

    bool triggered = false;
    bool listChanged = false;

    for (int i = 0; i < (int)schedules.size(); i++) {
        if (schedules[i].datetime == nowISO && !schedules[i].alerted) {
            schedules[i].alerted = true; 
            currentIndex = i;
            triggered = true;
            break;
        }
    }

    // Auto-clean expired items
    for (auto it = schedules.begin(); it != schedules.end(); ) {
        if (it->datetime < nowISO) {
            it = schedules.erase(it);
            listChanged = true;
            if (currentIndex >= (int)schedules.size()) currentIndex = 0;
        } else {
            ++it;
        }
    }

    if (listChanged) saveSchedules();
    return triggered;
}

void schedule_mode_add(const char* datetime, const char* title) {
    for (auto& item : schedules) {
        if (item.datetime == datetime && item.title == title) return;
    }
    schedules.push_back({String(datetime), String(title), false});
    saveSchedules();
}

void schedule_mode_update() {
    display_clear();
    
    oled.setFont(u8g2_font_6x12_tr);
    String header = String(wifi_get_time_string());
    
    if (schedules.size() > 0) {
        String fullDate = schedules[currentIndex].datetime;
        int tIndex = fullDate.indexOf('T');
        String scheTime = (tIndex != -1) ? fullDate.substring(tIndex + 1) : fullDate;
        
        header += " | Next: " + scheTime;
        
        oled.setFont(u8g2_font_etl14thai_t);
        display_draw_thai_stacked(0, 35, schedules[currentIndex].title.c_str());
        
        if (schedules.size() > 1) {
            oled.setFont(u8g2_font_4x6_tf);
            char buf[16];
            sprintf(buf, "%d/%d", currentIndex + 1, (int)schedules.size());
            oled.drawStr(100, 62, buf);
        }
    } else {
        header += " | No Plan";
        oled.setFont(u8g2_font_etl14thai_t);
        display_draw_thai_stacked(0, 40, "ไม่มีนัดหมาย");
    }

    oled.setFont(u8g2_font_6x12_tr);
    oled.drawStr(0, 10, header.c_str());
    oled.drawHLine(0, 12, 128);

    display_send();
}
