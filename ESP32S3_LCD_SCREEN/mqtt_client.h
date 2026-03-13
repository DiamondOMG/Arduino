#pragma once
#include <Arduino.h>

// MQTT Broker Config (EMQX Cloud - SSL)
#define MQTT_HOST     "u11f69c1.ala.asia-southeast1.emqxsl.com"
#define MQTT_PORT     8883
#define MQTT_USER     "esp32s3_led_screen"
#define MQTT_PASS     "3248671a"
#define MQTT_TOPIC    "screen_monitor"
#define MQTT_CLIENT_ID "ESP32S3_LCD"

#define MAX_STORES 50

struct StoreInfo {
  char name[32];
  int offlineHr;
  int offlineDays;
};

void mqtt_init();
void mqtt_update();
bool mqtt_is_connected();
int mqtt_get_offline_count();
StoreInfo* mqtt_get_offline_stores();
bool mqtt_has_new_data();
