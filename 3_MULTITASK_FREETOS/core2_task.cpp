#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include "core2_task.h"

// Task function รันบน Core 1
void print_freertos_task(void *pvParameters) {
    const TickType_t freertosInterval = pdMS_TO_TICKS(7000);

    Serial.println("--- Task: 'FreeRTOS' started on Core 1! ---");

    while (true) {
        Serial.println("<<<<<<< FreeRTOS (7-second task on Core 1)");
        vTaskDelay(freertosInterval);
    }
}

// ฟังก์ชันสำหรับสร้าง Task
void startCore2Task() {
  xTaskCreatePinnedToCore(
    print_freertos_task,
    "FreeRTOS_Task",
    10000,
    NULL,
    1,
    NULL,
    1        // CORE 1 (เปลี่ยนเป็น 0 ได้ตามต้องการ)
  );
}
