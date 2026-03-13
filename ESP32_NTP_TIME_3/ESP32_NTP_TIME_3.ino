#include "NTPTime.h"

const char* ssid = "omgdigital_4064";
const char* password = "60F&003ii4@4";

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid,password);
  while (WiFi.status() != WL_CONNECTED) delay(200);

  initNTP(); // ซิงค์เวลา
}

void loop() {
  unsigned long t = getUnixTime();
  Serial.println(t);
  delay(1000);
}
