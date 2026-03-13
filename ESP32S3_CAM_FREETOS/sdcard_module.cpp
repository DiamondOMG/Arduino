#include "sdcard_module.h"
#include <Arduino.h>
#include "FS.h"
#include "SD_MMC.h"
#include "board_config.h"

bool sdcard_init() {
    Serial.println("\n=== Initializing SD Card ===");

    SD_MMC.setPins(SDMMC_CLK, SDMMC_CMD, SDMMC_D0);

    // ✅ mount ที่ /sdcard (ใช้เฉพาะตอน begin)
    if (!SD_MMC.begin("/sdcard", true, false, SDMMC_FREQ_DEFAULT)) {
        Serial.println("SD Card Mount FAILED!");
        return false;
    }

    if (SD_MMC.cardType() == CARD_NONE) {
        Serial.println("No SD card detected");
        return false;
    }

    Serial.println("SD Card initialized OK");
    return true;
}

bool sdcard_save_jpeg(const char* path, camera_fb_t* fb) {
    Serial.print("Saving to: ");
    Serial.println(path);

    // ⚠️ path ต้องเป็น "/filename.jpg" เท่านั้น
    File file = SD_MMC.open(path, FILE_WRITE);
    if (!file) {
        Serial.println("Failed to open file for writing");
        return false;
    }

    size_t written = file.write(fb->buf, fb->len);
    file.close();

    if (written != fb->len) {
        Serial.println("Write incomplete");
        return false;
    }

    Serial.printf("Saved OK (%d bytes)\n", fb->len);
    return true;
}

bool sdcard_find_next_file(char* outPath, size_t maxLen) {
    // ✅ root หลัง mount คือ "/"
    File root = SD_MMC.open("/");
    if (!root) return false;

    File file;
    while ((file = root.openNextFile())) {
        if (!file.isDirectory()) {
            String name = file.name();
            if (name.endsWith(".jpg")) {
                snprintf(outPath, maxLen, "/%s", name.c_str());
                file.close();
                root.close();
                return true;
            }
        }
        file.close();
    }

    root.close();
    return false;
}

bool sdcard_delete(const char* path) {
    Serial.print("Deleting: ");
    Serial.println(path);

    if (SD_MMC.exists(path)) {
        return SD_MMC.remove(path);
    }
    return false;
}
