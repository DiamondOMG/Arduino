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

uint64_t getUnixTimeMs() {
  struct timeval tv;
  gettimeofday(&tv, NULL);
  // เอา วินาที*1000 + ไมโครวินาที/1000
  uint64_t time_in_millis = ((uint64_t)tv.tv_sec * 1000) + (tv.tv_usec / 1000);
  return time_in_millis;
}