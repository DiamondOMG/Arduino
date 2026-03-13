#pragma once
#include <Arduino.h>

// WiFi Configuration
#define WIFI_SSID "omgdigital_4064"
#define WIFI_PASS "60F&003ii4@4"

// NTP Configuration
#define NTP_SERVER "pool.ntp.org"
#define GMT_OFFSET_SEC 25200 // UTC+7 (7 * 3600)
#define DAYLIGHT_OFFSET_SEC 0
#define NTP_UPDATE_INTERVAL_MS 3600000 // 1 hour

void network_init();
void network_update();
bool network_is_connected();
String network_get_local_time();
