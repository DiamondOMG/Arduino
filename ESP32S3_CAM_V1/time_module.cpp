#include "time_module.h"
#include "board_config.h"

#include <Arduino.h>
#include <time.h>
#include <WiFi.h>

void time_init() {
    // 1. เช็คก่อนเลยว่ามีเวลาอยู่แล้วไหม (จากผลพวงการ Restart)
    time_t now = time(nullptr);
    if (now > 100000) {
        Serial.println("\nTime already set (from RTC Memory).");
        return; // ออกเลย ไม่ต้อง Sync ใหม่
    }

    // 2. ถ้ายังไม่มีเวลา ค่อยเริ่ม Sync
    configTime(GMT_OFFSET_SEC, DAYLIGHT_OFFSET, NTP_SERVER);
    Serial.print("Syncing NTP");
    
    int retry = 0;
    while (retry < 20) { // เพิ่ม retry เป็น 20 (10 วินาที) เผื่อ DHCP ช้า
        now = time(nullptr);
        if (now > 100000) {
            Serial.println("\nNTP synced!");
            return;
        }
        Serial.print(".");
        delay(500);
        retry++;
    }
    Serial.println("\nNTP sync failed.");
}

unsigned long getUnixTime() {
    time_t now = time(nullptr);
    if (now < 100000) return 0;
    return now;
}

unsigned long long getUnixTimeFull() {
    struct timeval tv; // struct ไม่ต้องเขียนก็ได้ใน c++ ใช้แค่บอก dev ว่าตัวแปรนี้เป็นประเภท โครงสร้าง (obj)
    gettimeofday(&tv, NULL); // ดึงค่าจาก System Clock (ที่ซิงค์กับ RTC แล้ว)
    
    if (tv.tv_sec < 100000) return 0;

    // สูตร: (วินาที * 1000) + (ไมโครวินาที / 1000)
    unsigned long long milliseconds = (unsigned long long)tv.tv_sec * 1000LL + (tv.tv_usec / 1000);
    
    return milliseconds;
}