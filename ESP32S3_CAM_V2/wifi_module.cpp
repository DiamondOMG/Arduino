#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>

#include "board_config.h"

void wifi_init() {
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  WiFi.setSleep(false);

  Serial.print("WiFi connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  delay(1000);
}

bool up_load_binary(const uint8_t* data, size_t len, const char* filename) {
  if (!data || len == 0 || !filename) return false;
  if (WiFi.status() != WL_CONNECTED) return false;

  WiFiClientSecure client;
  client.setInsecure(); // ngrok/https แบบง่ายสุด

  HTTPClient http;
  if (!http.begin(client, UPLOAD_URL)) {
    Serial.println("HTTP begin failed");
    return false;
  }

  http.setTimeout(12000); // 12s กันค้างนานเกิน
  http.addHeader("x-file-name", filename);
  http.addHeader("Content-Type", "application/octet-stream");

  int code = http.POST((uint8_t*)data, len);
  String resp = http.getString();
  http.end();

  Serial.printf("UPLOAD code=%d len=%u file=%s\n", code, (unsigned)len, filename);
  if (code <= 0) return false;
  return (code >= 200 && code < 300);
}
