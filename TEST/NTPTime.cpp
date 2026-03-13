#include "NTPTime.h"

void initNTP(const char* ntpServer, long gmtOffset, int daylightOffset) {
    configTime(gmtOffset, daylightOffset, ntpServer);

    Serial.print("Syncing NTP");
    int retry = 0;
    const int retry_max = 40;

    while (retry < retry_max) {
        time_t now = time(nullptr);
        if (now > 100000) {   // เวลาถูกซิงค์แล้ว
            Serial.println("\nNTP synced!");
            return;
        }
        Serial.print(".");
        retry++;
        delay(500);
    }

    Serial.println("\nNTP sync failed.");
}

unsigned long getUnixTime() {
    time_t now = time(nullptr);
    if (now < 100000) return 0;   // ยังไม่ซิงค์
    return now;
}

