#include "mqtt_client.h"
#include <WiFiClientSecure.h>
#include <PubSubClient.h>

static WiFiClientSecure espClient;
static PubSubClient mqttClient(espClient);

static StoreInfo offlineStores[MAX_STORES];
static int offlineCount = 0;
static bool newData = false;
static unsigned long lastReconnect = 0;

#include <ArduinoJson.h>
#include "schedule_mode.h"
#include "line_noti_mode.h"

static bool newNoti = false;

// ============================================
// Parse ข้อมูลจาก MQTT message
// ============================================
static void parseMessage(const char* payload) {
  StaticJsonDocument<512> doc;
  DeserializationError error = deserializeJson(doc, payload);

  if (error) {
    Serial.print("MQTT: JSON Parse failed: ");
    Serial.println(error.c_str());
    return;
  }

  // 1. Handle Schedule
  if (doc.containsKey("schedule")) {
    const char* dt = doc["schedule"]["datetime"];
    const char* title = doc["schedule"]["title"];
    if (dt && title) {
      schedule_mode_add(dt, title);
    }
  }

  // 2. Handle Notification
  if (doc.containsKey("noti")) {
    const char* msg = doc["noti"];
    if (msg) {
      line_noti_set(msg);
      newNoti = true;
      Serial.printf("MQTT: New Notification -> %s\n", msg);
    }
  }
}

// ... other existing methods ...

bool mqtt_has_new_noti() {
    if (newNoti) {
        newNoti = false;
        return true;
    }
    return false;
}

static void onMessage(char* topic, byte* payload, unsigned int length) {
  Serial.printf("MQTT Received [%s]: %d bytes\n", topic, length);
  char* msg = (char*)malloc(length + 1);
  if (!msg) return;
  memcpy(msg, payload, length);
  msg[length] = '\0';
  parseMessage(msg);
  free(msg);
}

static void reconnect() {
  if (mqttClient.connected()) return;
  if (millis() - lastReconnect < 5000) return; 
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

void mqtt_init() {
  espClient.setInsecure(); // Bypass cert verification for EMQX
  mqttClient.setServer(MQTT_HOST, MQTT_PORT);
  mqttClient.setBufferSize(2048); 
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
