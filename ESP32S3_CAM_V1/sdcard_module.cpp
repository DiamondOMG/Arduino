#include "sdcard_module.h"
#include <Arduino.h>
#include "FS.h"
#include "SD_MMC.h"
#include "board_config.h"
#include "time_module.h"

static File captureFile;
static uint32_t slotIndex = 0;

/* -------------------------------------------------- */
bool sdcard_init() {
    Serial.println("\n=== Initializing SD Card ===");

    SD_MMC.setPins(SDMMC_CLK, SDMMC_CMD, SDMMC_D0);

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

/* -------------------------------------------------- */
/* create + preallocate capture.bin */
bool sdcard_prepare_capture_file() {
    const uint32_t totalSize = (uint32_t)SLOT_TOTAL_SIZE * TOTAL_SLOTS;  // 32768000 bytes

    if (SD_MMC.exists(CAPTURE_FILE_PATH)) {
        Serial.println("capture.bin already exists, skipping pre-alloc");
    } else {
        Serial.println("Creating and pre-allocating capture.bin");

        File f = SD_MMC.open(CAPTURE_FILE_PATH, FILE_WRITE);
        if (!f) {
            Serial.println("Failed to create capture.bin");
            return false;
        }

        if (f.seek(totalSize - 1)) {
            f.write((uint8_t)0x00);
            f.close();  // close ก่อนเช็คขนาด

            // เช็คขนาดจริงหลัง close
            File checkFile = SD_MMC.open(CAPTURE_FILE_PATH, FILE_READ);
            if (checkFile) {
                uint32_t actualSize = checkFile.size();
                checkFile.close();
                Serial.printf("Preallocated %u bytes (~%.1f MB) | Actual file size after close: %u bytes\n", 
                              totalSize, totalSize / 1024.0f / 1024.0f, actualSize);
            } else {
                Serial.println("Failed to reopen for size check");
            }
        } else {
            Serial.println("Seek failed!");
            f.close();
            return false;
        }
    }

    // เปิดสำหรับเขียนต่อ
    captureFile = SD_MMC.open(CAPTURE_FILE_PATH, FILE_WRITE);
    if (!captureFile) {
        Serial.println("Failed to open capture.bin for writing");
        return false;
    }

    slotIndex = 0;
    return true;
}

/* -------------------------------------------------- */
/* write jpeg to fixed slot */
bool sdcard_write_slot(camera_fb_t* fb, uint32_t* outIndex) {
    if (!captureFile) return false;
    if (fb->len > SLOT_DATA_SIZE) {
        Serial.println("JPEG too large!");
        return false;
    }

    uint32_t index = slotIndex % TOTAL_SLOTS;
    uint32_t slotOffset = index * SLOT_TOTAL_SIZE;

    // ดึง timestamp
    unsigned long long ts = getUnixTimeFull();

    // สร้าง header (ตัวอย่างง่าย ๆ)
    char header[SLOT_HEADER_SIZE] = {0};
    snprintf(header, sizeof(header),
             "TIMESTAMP:%llu\n"
             "FILENAME:/%llu_DEV01.jpg\n"
             "SIZE:%u\n"
             "INDEX:%u\n",
             ts, ts, fb->len, index);

    // เขียน header ก่อน (offset = slotOffset)
    captureFile.seek(slotOffset);
    captureFile.write((uint8_t*)header, strlen(header));  // เขียนแค่ส่วนที่ใช้

    // เขียน JPEG ตามหลัง header
    captureFile.seek(slotOffset + SLOT_HEADER_SIZE);
    captureFile.write(fb->buf, fb->len);

    // Padding ที่เหลือของ data part (ถ้าต้องการ zero-fill)
    uint32_t pad = SLOT_DATA_SIZE - fb->len;
    if (pad > 0) {
        static uint8_t zero[64] = {0};
        while (pad > 0) {
            uint32_t w = min(pad, (uint32_t)sizeof(zero));
            captureFile.write(zero, w);
            pad -= w;
        }
    }

    // Flush เพื่อ sync (optional แต่ช่วยให้ขนาดไฟล์อัปเดตเร็วขึ้น)
    captureFile.flush();

    if (outIndex) *outIndex = index;
    slotIndex++;

    Serial.printf("Saved slot %u | TS: %llu | Size: %u bytes\n", index, ts, fb->len);
    return true;
}

/**
 * ฟังก์ชันทดสอบ: อ่าน JPEG จาก slot ที่กำหนด แล้วพิมพ์ข้อมูลพื้นฐาน
 * ใช้สำหรับตรวจสอบว่าอ่านข้าม core ได้จริงหรือไม่
 * 
 * @param index หมายเลข slot ที่ต้องการทดสอบ (0 ถึง TOTAL_SLOTS-1)
 * @return true ถ้าอ่านได้บางส่วน, false ถ้าอ่านไม่ได้เลย
 */
bool sdcard_test_read_slot(uint32_t index) {
    if (!captureFile) {
        Serial.println("ERROR: captureFile ยังไม่เปิดอยู่!");
        return false;
    }

    uint32_t real_index = index % TOTAL_SLOTS;
    uint32_t offset = real_index * SLOT_TOTAL_SIZE;

    Serial.printf("\n=== ทดสอบอ่าน slot %u (offset = %u) ===\n", real_index, offset);

    // 1. พยายามไปที่ตำแหน่งเริ่มต้นของ slot
    if (!captureFile.seek(offset)) {
        Serial.println("ERROR: seek ไปยัง offset ไม่ได้");
        return false;
    }

    // 2. อ่าน header มาดูหน่อย (128 bytes)
    uint8_t header_buf[SLOT_HEADER_SIZE];
    size_t header_read = captureFile.read(header_buf, SLOT_HEADER_SIZE);

    if (header_read == 0) {
        Serial.println("ยังไม่มีข้อมูลใน slot นี้ (header ว่าง)");
        return false;
    }

    Serial.printf("อ่าน header ได้ %u bytes\n", header_read);

    // พิมพ์ header แบบ hex สั้น ๆ เพื่อดูว่ามีข้อมูลจริงไหม
    Serial.print("Header (first 64 bytes hex): ");
    for (int i = 0; i < 64 && i < header_read; i++) {
        if (i % 16 == 0) Serial.println();
        Serial.printf("%02X ", header_buf[i]);
    }
    Serial.println();

    // 3. พยายามข้าม header แล้วอ่านข้อมูล JPEG
    if (!captureFile.seek(offset + SLOT_HEADER_SIZE)) {
        Serial.println("ERROR: seek ข้าม header ไม่ได้");
        return false;
    }

    // อ่าน JPEG สูงสุด 1KB เพื่อทดสอบ (ไม่ต้องอ่านทั้งหมดเพื่อความเร็ว)
    uint8_t jpeg_test_buf[1024];
    size_t jpeg_read = captureFile.read(jpeg_test_buf, sizeof(jpeg_test_buf));

    if (jpeg_read == 0) {
        Serial.println("ไม่สามารถอ่านข้อมูล JPEG ได้เลย");
        return false;
    }

    Serial.printf("อ่านข้อมูล JPEG ได้ %u bytes (ทดสอบ 1KB)\n", jpeg_read);

    // ตรวจสอบ JPEG signature (เริ่มต้นด้วย FF D8)
    if (jpeg_read >= 2 && jpeg_test_buf[0] == 0xFF && jpeg_test_buf[1] == 0xD8) {
        Serial.println("→ พบ JPEG signature (FF D8) → น่าจะเป็นภาพจริง!");
    } else {
        Serial.println("→ ไม่พบ JPEG signature อาจยังไม่เขียนครบ หรือข้อมูลเสีย");
    }

    Serial.println("=================== ทดสอบเสร็จ ===================\n");
    return true;
}
