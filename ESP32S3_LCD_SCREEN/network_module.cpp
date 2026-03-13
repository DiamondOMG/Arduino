#include "network_module.h"
#include <WiFi.h>
#include "time.h"

static unsigned long lastNTPUpdate = 0;
static bool wifiConnected = false;

void network_init() {
  Serial.println("Connecting to WiFi...");
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  
  // รอเชื่อมต่อ (Non-blocking ในอนาคต แต่ตอนเริ่มขอให้ติดก่อน)
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    wifiConnected = true;
    Serial.println("\nWiFi Connected!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());

    // ตั้งค่า NTP ครั้งแรก
    configTime(GMT_OFFSET_SEC, DAYLIGHT_OFFSET_SEC, NTP_SERVER);
    lastNTPUpdate = millis();
    Serial.println("NTP Time Initialized");
  } else {
    Serial.println("\nWiFi Connection Failed!");
  }
}

void network_update() {
  // เช็คสถานะ WiFi
  wifiConnected = (WiFi.status() == WL_CONNECTED);

  // อัปเดต NTP ทุก 1 ชั่วโมง
  if (wifiConnected && (millis() - lastNTPUpdate > NTP_UPDATE_INTERVAL_MS)) {
    configTime(GMT_OFFSET_SEC, DAYLIGHT_OFFSET_SEC, NTP_SERVER);
    lastNTPUpdate = millis();
    Serial.println("NTP Time Updated");
  }
}

bool network_is_connected() {
  return wifiConnected;
}

String network_get_local_time() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    return "Time Not Set";
  }
  char buff[20];
  strftime(buff, sizeof(buff), "%H:%M:%S", &timeinfo);
  return String(buff);
}
