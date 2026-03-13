#include "mqtt_client.h"
#include <WiFiClientSecure.h>
#include <PubSubClient.h>

static WiFiClientSecure espClient;
static PubSubClient mqttClient(espClient);

static StoreInfo offlineStores[MAX_STORES];
static int offlineCount = 0;
static bool newData = false;
static unsigned long lastReconnect = 0;

// ============================================
// Parse ข้อมูลจาก MQTT message
// รูปแบบ: {"msg":"Store|hr|days,Store2|hr|days,..."}
// ============================================
static void parseMessage(const char* payload) {
  // หา "msg":" แล้วดึงค่าออกมา
  const char* start = strstr(payload, "\"msg\":\"");
  if (!start) return;
  start += 7; // ข้าม "msg":"

  const char* end = strchr(start, '"');
  if (!end) return;

  // Copy ข้อมูลมาทำงาน
  int len = end - start;
  char* buf = (char*)malloc(len + 1);
  if (!buf) return;
  strncpy(buf, start, len);
  buf[len] = '\0';

  offlineCount = 0;

  // แยกด้วย , (แต่ละ Store)
  char* token = strtok(buf, ",");
  while (token && offlineCount < MAX_STORES) {
    // แยกด้วย | (Name|Hr|Days)
    char name[32] = "";
    int hr = 0, days = 0;

    char* p1 = strchr(token, '|');
    if (p1) {
      int nameLen = min((int)(p1 - token), 31);
      strncpy(name, token, nameLen);
      name[nameLen] = '\0';

      char* p2 = strchr(p1 + 1, '|');
      if (p2) {
        hr = atoi(p1 + 1);
        days = atoi(p2 + 1);
      }
    }

    // เก็บเฉพาะ Store ที่มี Offline (hr > 0 หรือ days > 0)
    if ((hr > 0 || days > 0) && strlen(name) > 0) {
      strncpy(offlineStores[offlineCount].name, name, 31);
      offlineStores[offlineCount].offlineHr = hr;
      offlineStores[offlineCount].offlineDays = days;
      offlineCount++;
    }

    token = strtok(NULL, ",");
  }

  free(buf);
  newData = true;
  Serial.printf("MQTT: Parsed %d offline stores\n", offlineCount);
}

// ============================================
// Callback เมื่อได้รับข้อความ
// ============================================
static void onMessage(char* topic, byte* payload, unsigned int length) {
  Serial.printf("MQTT Received [%s]: %d bytes\n", topic, length);
  char* msg = (char*)malloc(length + 1);
  if (!msg) return;
  memcpy(msg, payload, length);
  msg[length] = '\0';
  parseMessage(msg);
  free(msg);
}

// ============================================
// เชื่อมต่อ Broker
// ============================================
static void reconnect() {
  if (mqttClient.connected()) return;
  if (millis() - lastReconnect < 5000) return; // รอ 5 วินาทีก่อน Retry
  lastReconnect = millis();

  Serial.print("MQTT Connecting... ");
  if (mqttClient.connect(MQTT_CLIENT_ID, MQTT_USER, MQTT_PASS)) {
    Serial.println("Connected!");
    mqttClient.subscribe(MQTT_TOPIC);
    Serial.printf("Subscribed to: %s\n", MQTT_TOPIC);
  } else {
    Serial.printf("Failed, rc=%d\n", mqttClient.state());
  }
}

// ============================================
// API
// ============================================
void mqtt_init() {
  espClient.setInsecure(); // ข้าม Certificate verification
  mqttClient.setServer(MQTT_HOST, MQTT_PORT);
  mqttClient.setBufferSize(2048); // ข้อมูล Store เยอะ ต้องขยาย Buffer
  mqttClient.setCallback(onMessage);
}

void mqtt_update() {
  if (!mqttClient.connected()) {
    reconnect();
  }
  mqttClient.loop();
}

bool mqtt_is_connected() {
  return mqttClient.connected();
}

int mqtt_get_offline_count() {
  return offlineCount;
}

StoreInfo* mqtt_get_offline_stores() {
  return offlineStores;
}

bool mqtt_has_new_data() {
  if (newData) {
    newData = false;
    return true;
  }
  return false;
}
