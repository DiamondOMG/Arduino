#include <WiFi.h>
#include <time.h>

const char* ssid = "omgdigital_4060";
const char* password = "60F&003ii4@4";

// ฟังก์ชันตั้งค่า NTP
void initNTP(const char* ntpServer = "pool.ntp.org", long gmtOffset = 7 * 3600, int daylightOffset = 0) {
    configTime(gmtOffset, daylightOffset, ntpServer);

    Serial.print("Syncing NTP");
    int retry = 0;
    const int retry_max = 10;

    while (retry < retry_max) {
        time_t now = time(nullptr);
        if (now > 100000) {   // เวลาถูกซิงค์แล้ว
            Serial.println("\nNTP synced!");
            return;
        }
        Serial.print(".");
        retry++;
        delay(500);
    }

    Serial.println("\nNTP sync failed.");
}

// ฟังก์ชันรับค่าเวลาเป็นมิลลิวินาที (13 หลัก)
unsigned long long getUnixTimeMillis() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    
    unsigned long long milliseconds = (unsigned long long)tv.tv_sec * 1000ULL + tv.tv_usec / 1000ULL;
    return milliseconds;
}

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(200);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected!");

  initNTP(); // ซิงค์เวลา
}

void loop() {
  unsigned long long t = getUnixTimeMillis(); // รับค่าเวลา 13 หลัก
  Serial.println(t); // พิมพ์ค่าเวลา 13 หลัก
  delay(1000);
}