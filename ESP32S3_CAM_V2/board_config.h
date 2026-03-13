#ifndef BOARD_CONFIG_H
#define BOARD_CONFIG_H

// ===========================
// Select camera model
// ===========================
#define CAMERA_MODEL_ESP32S3_EYE   // เปลี่ยนตรงนี้ถ้าใช้บอร์ดอื่น

// ===========================
// Camera pins (ESP32S3_EYE)
// ===========================
#define PWDN_GPIO_NUM  -1
#define RESET_GPIO_NUM -1
#define XCLK_GPIO_NUM  15
#define SIOD_GPIO_NUM  4
#define SIOC_GPIO_NUM  5
#define Y2_GPIO_NUM    11
#define Y3_GPIO_NUM    9
#define Y4_GPIO_NUM    8
#define Y5_GPIO_NUM    10
#define Y6_GPIO_NUM    12
#define Y7_GPIO_NUM    18
#define Y8_GPIO_NUM    17
#define Y9_GPIO_NUM    16
#define VSYNC_GPIO_NUM 6
#define HREF_GPIO_NUM  7
#define PCLK_GPIO_NUM  13

// LED pin (ถ้ามี)
#define LED_GPIO_NUM 2

// ===========================
// SD card pins (ESP32S3-CAM uses SDMMC)
// ===========================
#define SDMMC_CMD 38
#define SDMMC_CLK 39
#define SDMMC_D0  40
#define SDMMC_D1  -1  // ไม่ใช้
#define SDMMC_D2  -1
#define SDMMC_D3  -1

#define SLOT_HEADER_SIZE    128     // คงที่ 128 bytes (เหลือเฟือ)
#define SLOT_DATA_SIZE      (40 * 1024)  // 20KB สำหรับ JPEG
#define SLOT_TOTAL_SIZE     (SLOT_HEADER_SIZE + SLOT_DATA_SIZE)
#define TOTAL_SLOTS         800     // ~32MB + header overhead เล็กน้อย
#define CAPTURE_FILE_PATH   "/capture.bin"

// ===========================
// WiFi credentials
// ===========================
#define WIFI_SSID     "omgdigital_4064"
#define WIFI_PASSWORD "60F&003ii4@4"
#define UPLOAD_URL "https://camera_ai.actbot.online/upload_binary?folder=IMAGE_002"

// ===========================
// Time
// ===========================
#define NTP_SERVER       "pool.ntp.org"
#define GMT_OFFSET_SEC   (7 * 3600)
#define DAYLIGHT_OFFSET  0
// ===========================
// Pir sensor
// ===========================
#define PIR_GPIO_NUM 14

// ===========================
// PSRAM pool (CAP) camera -> psram -> SD
// ===========================
#define PSRAM_CAP_POOL_BLOCKS   12
#define PSRAM_CAP_BLOCK_SIZE    (48 * 1024)
#define PSRAM_CAP_QUEUE_LEN     PSRAM_CAP_POOL_BLOCKS

// ===========================
// PSRAM pool (SEND) SD -> psram -> POST
// ===========================
#define PSRAM_SEND_POOL_BLOCKS  6
#define PSRAM_SEND_BLOCK_SIZE   (48 * 1024)
#define PSRAM_SEND_QUEUE_LEN    PSRAM_SEND_POOL_BLOCKS




#endif  // BOARD_CONFIG_H
