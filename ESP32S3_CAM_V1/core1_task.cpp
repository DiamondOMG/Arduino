#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

#include "camera_module.h"
#include "sdcard_module.h"
#include "pir_sensor_module.h"

// ตัวแปรสถานะ (ใช้ volatile เพราะหลาย task เข้าถึงพร้อมกัน)
static volatile int32_t time_for_capture = 0;  // หน่วย = วินาที

// ค่าคงที่
static const TickType_t CAPTURE_INTERVAL    = pdMS_TO_TICKS(200);   // ถ่ายทุก 200ms (~5fps)
static const TickType_t DECREMENT_INTERVAL  = pdMS_TO_TICKS(1000);  // ลดทุก 1 วินาที

// --------------------------------------------------
// Task 1 : ตรวจจับ PIR + ต่อเวลาแบบเต็มเมื่อเจอ
// --------------------------------------------------
void pir_detect_task(void *pvParameters) {
    const TickType_t interval = pdMS_TO_TICKS(100);  // ตรวจบ่อยหน่อย ~10Hz

    Serial.println("PIR Detect Task started");
    pir_init();

    while (true) {
        if (detect_pir_sensor()) {
            // พบการเคลื่อนไหว → รีเซ็ต/ต่อเวลาเป็น 5 วินาทีเต็ม
            time_for_capture = 5;
            Serial.println("MOTION! → time_for_capture = 5 sec");
        }

        vTaskDelay(interval);
    }
}

// --------------------------------------------------
// Task 2 : นับถอยหลัง ลดเวลา ทุกๆ 1 วินาที
// --------------------------------------------------
void time_decrement_task(void *pvParameters) {
    Serial.println("Time Decrement Task started");

    while (true) {
        if (time_for_capture > 0) {
            time_for_capture--;
            Serial.printf("Time remain: %d sec\n", time_for_capture);
        }

        vTaskDelay(DECREMENT_INTERVAL);
    }
}

// --------------------------------------------------
// Task 3 : ถ่ายรูปเมื่อยังมีเวลาเหลือ
// --------------------------------------------------
void camera_capture_task(void *pvParameters) {
    Serial.println("Camera Capture Task started");

    while (true) {
        if (time_for_capture > 0) {
            camera_fb_t* fb = camera_capture();
            if (fb) {
                uint32_t index;
                if (sdcard_write_slot(fb, &index) == ESP_OK) {
                    Serial.printf("CAPTURED → slot %u (time remain %d sec)\n", 
                                 index, time_for_capture);
                }
                camera_release(fb);
            }
        }

        vTaskDelay(CAPTURE_INTERVAL);
    }
}

// --------------------------------------------------
// สร้างทั้ง 3 Task
// --------------------------------------------------
void startCore1Task() {
    // Task PIR ตรวจจับ (สำคัญมาก → priority สูงสุด)
    xTaskCreatePinnedToCore(
        pir_detect_task,
        "PIR_Detect",
        4096,
        NULL,
        3,          // priority สูงสุด
        NULL,
        1
    );

    // Task นับถอยหลัง (สำคัญรองลงมา)
    xTaskCreatePinnedToCore(
        time_decrement_task,
        "Time_Dec",
        3072,
        NULL,
        2,
        NULL,
        1
    );

    // Task ถ่ายรูป (ใช้ stack เยอะสุด)
    xTaskCreatePinnedToCore(
        camera_capture_task,
        "Cam_Capture",
        8192,
        NULL,
        1,          // priority ต่ำสุด (แต่ยังทำงานต่อเนื่อง)
        NULL,
        1
    );
}