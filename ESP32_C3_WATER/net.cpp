#include "net.h"
#include "config.h"
#include <WiFi.h>
#include <Arduino.h>
#include <esp_sntp.h>

void connectAndSyncNTP() {
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED) {
    if (millis() - start > WIFI_TIMEOUT_MS) {
      WiFi.disconnect(true);
      WiFi.mode(WIFI_OFF);
      return;
    }
    delay(200);
  }

  configTime(GMT_OFFSET_SEC, DST_OFFSET_SEC, NTP_SERVER);

  // รอ NTP sync สูงสุด 5 วิ
  struct tm timeinfo;
  unsigned long ntpStart = millis();
  while (!getLocalTime(&timeinfo)) {
    if (millis() - ntpStart > 5000) break;
    delay(200);
  }

  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);
}
