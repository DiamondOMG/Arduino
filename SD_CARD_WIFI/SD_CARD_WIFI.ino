#include "FS.h"
#include "SD_MMC.h"
#include <WiFi.h>
#include <HTTPClient.h>

// Wi-Fi
const char* ssid = "omgdigital_4064";
const char* password = "60F&003ii4@4";
const char* serverUrl = "https://a79d668cc454.ngrok-free.app/upload";


void setup() {
  Serial.begin(115200);

  // ต่อ Wi-Fi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected to WiFi!");

  // เริ่ม SD card
  if(!SD_MMC.begin()){
    Serial.println("SD_MMC Mount Failed");
    return;
  }

  // ตัวอย่าง: อัปโหลดไฟล์ทั้งหมดใน SD root
  File root = SD_MMC.open("/");
  uploadFiles(root);
  root.close();
}

void loop() {
  // ไม่ทำอะไรใน loop
}

void uploadFiles(File dir){
  while(true){
    File file = dir.openNextFile();
    if(!file) break;

    if(!file.isDirectory()){
      Serial.print("Uploading: "); Serial.println(file.name());
      uploadFile(file);
      file.close();
      delay(500); // ให้เวลาระหว่างไฟล์
    } else {
      file.close();
    }
  }
}

void uploadFile(File &file){
  if(WiFi.status() == WL_CONNECTED){
    HTTPClient http;
    http.begin(serverUrl);

    // *** ส่วนที่แก้ไข: เพิ่ม Custom Header และ Content-Type ***
    
    // 1. เพิ่ม Custom Header X-File-Name เพื่อส่งชื่อไฟล์
    http.addHeader("X-File-Name", file.name()); 
    
    // 2. ตั้งค่า Content-Type เป็น Raw Bytes
    http.addHeader("Content-Type", "application/octet-stream"); 
    
    // 3. ใช้ POST ส่งไฟล์แบบ Raw Body (เหมือนเดิม)
    int httpCode = http.sendRequest("POST", &file, file.size());

    if(httpCode > 0){
      Serial.printf("Uploaded %s, HTTP code: %d\n", file.name(), httpCode);
    } else {
      Serial.printf("Upload failed: %s\n", http.errorToString(httpCode).c_str());
    }

    http.end();
  } else {
    Serial.println("WiFi Disconnected");
  }
}
