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

// ===========================
// WiFi credentials
// ===========================
#define WIFI_SSID     "omgdigital_4064"
#define WIFI_PASSWORD "60F&003ii4@4"

// ===========================
// Time
// ===========================
#define NTP_SERVER       "pool.ntp.org"
#define GMT_OFFSET_SEC   (7 * 3600)
#define DAYLIGHT_OFFSET  0

#endif  // BOARD_CONFIG_H
