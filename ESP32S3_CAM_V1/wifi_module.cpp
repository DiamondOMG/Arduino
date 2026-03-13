#include <Arduino.h>
#include <WiFi.h>
#include "board_config.h"  // มี WIFI_SSID, WIFI_PASSWORD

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

    delay(1000); // รอ 1 วินาทีให้ Network Stack นิ่งจริงๆ
}
