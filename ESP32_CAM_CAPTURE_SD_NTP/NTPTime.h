#ifndef NTP_TIME_H
#define NTP_TIME_H

#include <time.h>
#include <WiFi.h>

void initNTP(const char* ntpServer = "pool.ntp.org", long gmtOffset = 7 * 3600, int daylightOffset = 0);
unsigned long getUnixTime();
uint64_t getUnixTimeMs();

#endif
