#include "esp_camera.h"
#include "FS.h"
#include "SD_MMC.h"

// ======================================
// 1. PINOUT กล้อง (สำหรับ ESP32-S3-CAM N16R8)
// ======================================
#define PWDN_GPIO_NUM     -1
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM     15
#define SIOD_GPIO_NUM      4   // SDA
#define SIOC_GPIO_NUM      5   // SCL

#define Y9_GPIO_NUM       16
#define Y8_GPIO_NUM       17
#define Y7_GPIO_NUM       18
#define Y6_GPIO_NUM       12
#define Y5_GPIO_NUM       10
#define Y4_GPIO_NUM        8
#define Y3_GPIO_NUM        9
#define Y2_GPIO_NUM       11

#define VSYNC_GPIO_NUM     6
#define HREF_GPIO_NUM      7
#define PCLK_GPIO_NUM     13

// ======================================
// 2. PINOUT SD Card (สำหรับ ESP32-S3-CAM N16R8)
// ======================================
#define SD_MMC_CMD 38
#define SD_MMC_CLK 39
#define SD_MMC_D0  40

int pictureNumber = 0;
unsigned long previousHiTime = 0;
const long hiInterval = 200; 	 

// ---------------------
// ฟังก์ชันถ่ายรูป + เซฟ
// ---------------------
void takeAndSavePhoto() {
  if (millis() - previousHiTime >= hiInterval) {
    previousHiTime = millis();
    pictureNumber++;

    camera_fb_t * fb = esp_camera_fb_get();
    if (!fb) {
      Serial.println("Camera capture failed!");
      return;
    }

    String path = "/pic" + String(pictureNumber) + ".jpg";
    Serial.printf("Saving: %s (%d bytes)\n", path.c_str(), fb->len);

    File file = SD_MMC.open(path, FILE_WRITE);
    if (!file) {
      Serial.println("File open failed!");
    } else {
      file.write(fb->buf, fb->len);
      file.close();
      Serial.println("Saved!");
    }

    esp_camera_fb_return(fb);
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("=== ESP32-S3-CAM Init ===");

  // ---------- CAMERA CONFIG ----------
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;
  config.pin_sccb_sda = SIOD_GPIO_NUM;
  config.pin_sccb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;

  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;

  // *** ตั้งค่าสำหรับ ESP32-S3 (มี PSRAM) ***
  config.frame_size = FRAMESIZE_VGA; // 1600x1200 (หรือ FRAMESIZE_VGA เพื่อความเร็ว)
  config.jpeg_quality = 10;
  config.fb_count = 2; // ใช้ 2 buffers เพราะมี PSRAM
  config.fb_location = CAMERA_FB_IN_PSRAM; // บังคับใช้ PSRAM

  if (esp_camera_init(&config) != ESP_OK) {
    Serial.println("Camera init failed");
    return;
  }
  Serial.println("Camera init OK");

  // ---------- SD Card Init (ส่วนที่แก้) ----------
  
  // *** บรรทัดสำคัญ: ต้อง set pins ก่อน begin สำหรับ S3-CAM จีน ***
  SD_MMC.setPins(SD_MMC_CLK, SD_MMC_CMD, SD_MMC_D0);

  if (!SD_MMC.begin("/sdcard", true)) { // true = 1-bit mode
    Serial.println("SD mount failed!");
    return;
  }
  Serial.println("SD Card Mounted Successfully!");
  Serial.println("Start capturing every 5 seconds...");
}

void loop() {
  takeAndSavePhoto();
}