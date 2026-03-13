#include "button_module.h"
#include "ir_module.h"

// Define Pins from Config
// Rows
const int ROW_PINS[4] = {BTN_ROW_0, BTN_ROW_1, BTN_ROW_2, BTN_ROW_3};
// Columns
const int COL_PINS[4] = {BTN_COL_0, BTN_COL_1, BTN_COL_2, BTN_COL_3};

void initButtons() {
    // Set Row pins as Outputs (initially HIGH)
    for (int i = 0; i < 4; i++) {
        pinMode(ROW_PINS[i], OUTPUT);
        digitalWrite(ROW_PINS[i], HIGH);
    }
    
    // Set Column pins as Inputs with Pullup
    for (int i = 0; i < 4; i++) {
        pinMode(COL_PINS[i], INPUT_PULLUP);
    }

    // Extra Buttons
    pinMode(BTN_EXTRA_1, INPUT_PULLUP);
    pinMode(BTN_EXTRA_2, INPUT_PULLUP);
}

int scanKeypad() {
    // Check Extra Buttons (Active LOW)
    if (digitalRead(BTN_EXTRA_1) == LOW) return 17;
    if (digitalRead(BTN_EXTRA_2) == LOW) return 18;

    for (int r = 0; r < 4; r++) {
        // Activate Row (LOW)
        digitalWrite(ROW_PINS[r], LOW);
        
        // CHeck Columns
        for (int c = 0; c < 4; c++) {
            if (digitalRead(COL_PINS[c]) == LOW) {
                // Button Pressed
                // Wait for release or simple debounce can be handled here or outside
                // For now, just return the number
                
                // Deactivate Row before returning
                digitalWrite(ROW_PINS[r], HIGH);
                
                // Calculation: กลับลำดับแถวเพื่อให้ 1-4 อยู่ล่างสุด และ 13-16 อยู่บนสุด
                return ((3 - r) * 4) + (c + 1);
            }
        }
        
        // Deactivate Row (HIGH)
        digitalWrite(ROW_PINS[r], HIGH);
    }
    
    return 0; // No key pressed
}

int last_button = 0;

void check_buttons() {
    int current_button = scanKeypad();
    
    // พิมพ์เมื่อมีการกดปุ่ม (และเปลี่ยนจากสถานะว่าง หรือเปลี่ยนปุ่ม)
    if (current_button != 0 && current_button != last_button) {
        Serial.print(F("Button Pressed: "));
        Serial.println(current_button);
        
        // เรียกใช้การส่ง IR ตามปุ่มที่กด
        process_ir_action(current_button);
        
        last_button = current_button;
        delay(50); // debounce สั้นๆ
    } 
    // รีเซ็ตสถานะเมื่อปล่อยปุ่ม
    else if (current_button == 0) {
        last_button = 0;
    }
}
