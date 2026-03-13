#include "FS.h"
#include "SD_MMC.h"

// กำหนดขา Pin สำหรับ ESP32-S3-CAM (บอร์ดจีนส่วนใหญ่ใช้ขานี้)
#define SD_MMC_CMD 38
#define SD_MMC_CLK 39
#define SD_MMC_D0  40

void setup() {
  Serial.begin(115200);
  // รอให้ Serial Monitor เชื่อมต่อ (อาจจะเอาออกได้ถ้าไม่ได้ต่อคอม)
  // while (!Serial); 
  delay(2000); // รอไฟนิ่งแป๊บนึง

  Serial.println("\n=== ESP32-S3-CAM SD Card Test (Custom Pins) ===");

  // --- จุดสำคัญที่ต้องเพิ่ม ---
  // ต้องบอกบอร์ดว่า SD Card ต่ออยู่ขาไหน
  SD_MMC.setPins(SD_MMC_CLK, SD_MMC_CMD, SD_MMC_D0);

  // เริ่มต้น SD Card ในโหมด 1-bit
  // พารามิเตอร์: mountpoint, mode1bit, format_if_fail, freq_khz
  if (!SD_MMC.begin("/sdcard", true, false, SDMMC_FREQ_DEFAULT)) {
    Serial.println("SD Card Mount FAILED!");
    Serial.println("ตรวจสอบ:");
    Serial.println("1. เสียบการ์ดแน่นไหม?");
    Serial.println("2. การ์ด Format เป็น FAT32 หรือยัง?");
    Serial.println("3. ลองเปลี่ยนเลขขา Pin ในโค้ด (บางบอร์ดจีนสลับขา 38 กับ 39)");
    return;
  }

  uint8_t cardType = SD_MMC.cardType();
  if (cardType == CARD_NONE) {
    Serial.println("No SD card detected");
    return;
  }

  Serial.print("SD Card Type: ");
  if(cardType == CARD_MMC) Serial.println("MMC");
  else if(cardType == CARD_SD) Serial.println("SDSC");
  else if(cardType == CARD_SDHC) Serial.println("SDHC");
  else Serial.println("UNKNOWN");

  uint64_t cardSize = SD_MMC.cardSize() / (1024 * 1024);
  Serial.printf("SD Card Size: %llu MB\n", cardSize);
  
  Serial.printf("Total space: %llu MB\n", SD_MMC.totalBytes() / (1024 * 1024));
  Serial.printf("Used space: %llu MB\n", SD_MMC.usedBytes() / (1024 * 1024));

  listDir(SD_MMC, "/", 0);
}

void loop() {
  delay(1000);
}

void listDir(fs::FS &fs, const char * dirname, uint8_t levels) {
  Serial.printf("Listing directory: %s\n", dirname);

  File root = fs.open(dirname);
  if (!root) {
    Serial.println("Failed to open directory");
    return;
  }
  if (!root.isDirectory()) {
    Serial.println("Not a directory");
    return;
  }

  File file = root.openNextFile();
  while (file) {
    if (file.isDirectory()) {
      Serial.print("  DIR : ");
      Serial.println(file.name());
      if (levels) {
        listDir(fs, file.name(), levels - 1);
      }
    } else {
      Serial.print("  FILE: ");
      Serial.print(file.name());
      Serial.print("  SIZE: ");
      Serial.println(file.size());
    }
    file = root.openNextFile();
  }
}