#include "ir_module.h"

// บังคับใช้ TIM1 สำหรับ STM32F031
#define STM32_TIMER_NUMBER 1
#include <IRremote.hpp>

#define IR_RECEIVE_PIN PC13
#define IR_SEND_PIN    PB6

// กำหนด Address จากที่อ่านได้ (0xA956)
const uint16_t IR_ADDRESS = 0xA956;

void init_ir() {
    Serial.println(F("START : init_ir (Send & Receive)"));
    
    // เริ่มต้นตัวรับ IR
    IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);
    
    // เริ่มต้นตัวส่ง IR (PB6)
    IrSender.begin(IR_SEND_PIN, ENABLE_LED_FEEDBACK);
    
    Serial.print(F("IR Receiver: PC13, IR Sender: PB6, Address: 0x"));
    Serial.println(IR_ADDRESS, HEX);
}

void read_ir() {
    if (IrReceiver.decode()) {
        Serial.println(F("--- IR Data Received ---"));
        Serial.print(F("Protocol: "));
        Serial.println(getProtocolString(IrReceiver.decodedIRData.protocol));
        Serial.print(F("Address: 0x"));
        Serial.println(IrReceiver.decodedIRData.address, HEX);
        Serial.print(F("Command: 0x"));
        Serial.println(IrReceiver.decodedIRData.command, HEX);
        IrReceiver.resume();
    }
}

// Low-level function สำหรับส่งสัญญาณ NEC
void send_ir_nec(uint16_t address, uint8_t command) {
    Serial.print(F("Sending IR -> Addr: 0x"));
    Serial.print(address, HEX);
    Serial.print(F(", Cmd: 0x"));
    Serial.println(command, HEX);
    
    // ส่งสัญญาณ NEC (3 ครั้ง เพื่อความแม่นยำ หรือตามต้องการ)
    IrSender.sendNEC(address, command, 0); 
}

// High-level function: แมปปุ่มจาก Keypad ไปยังคำสั่ง IR
void process_ir_action(int button_id) {
    uint8_t cmd = 0;
    bool valid = true;

    switch (button_id) {
        case 1:  cmd = 0x21; Serial.println(F("[Action] เปิด")); break;
        case 2:  cmd = 0x05; Serial.println(F("[Action] บน")); break;
        case 3:  cmd = 0x43; Serial.println(F("[Action] ปิด")); break;
        case 5:  cmd = 0x08; Serial.println(F("[Action] ซ้าย")); break;
        case 6:  cmd = 0x09; Serial.println(F("[Action] OK")); break;
        case 7:  cmd = 0x0A; Serial.println(F("[Action] ขวา")); break; // แมปปุ่ม 7 เป็นขวา
        case 10: cmd = 0x0D; Serial.println(F("[Action] ล่าง")); break;
        default: valid = false; break;
    }

    if (valid) {
        send_ir_nec(IR_ADDRESS, cmd);
    }
}

void ir_send_test() {
    Serial.println(F("[Test] ส่งสัญญาณ: เปิด"));
    send_ir_nec(IR_ADDRESS, 0x21); // 0x21 คือคำสั่ง "เปิด" จาก process_ir_action
    delay(500);
}
