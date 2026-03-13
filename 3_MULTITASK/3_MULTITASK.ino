// ----------------------------------------------------
// 1. ตัวแปรสำหรับจับเวลา (Timing Variables)
// ----------------------------------------------------
unsigned long previousHiTime = 0;
const long hiInterval = 3000;      // 3 วินาที

unsigned long previousHelloTime = 0;
const long helloInterval = 5000;   // 5 วินาที

unsigned long previousPrintTime = 0;
// กำหนดให้ Print Interval เท่ากับ 1 วินาที เพื่อให้ Count เป็น 1, 2, 3, ...
const long printInterval = 1000;   // 1 วินาที

long counter = 0;                  // ตัวแปรสำหรับนับ

// ----------------------------------------------------
// 2. ฟังก์ชันงานย่อย (Tasks)
// ----------------------------------------------------

void say_hi_every_3_sec() {
  if (millis() - previousHiTime >= hiInterval) {
    previousHiTime = millis();
    Serial.println(">>> Hi! (3-second task)");
  }
}

void say_hellop_every_5_sec() {
  if (millis() - previousHelloTime >= helloInterval) {
    previousHelloTime = millis();
    Serial.println(">>>>> Hello! (5-second task)");
  }
}

void print_count() {
  
  // ตรวจสอบเวลา: ถ้าถึงเวลา 1 วินาทีผ่านไป
  if (millis() - previousPrintTime >= printInterval) {
    previousPrintTime = millis(); // อัปเดตเวลาล่าสุด
    
    // นับเพิ่ม 1 ครั้งต่อ 1 วินาที
    counter++; 

    Serial.print("Count: ");
    Serial.println(counter);
  }
}

// ----------------------------------------------------
// 3. Setup และ Loop
// ----------------------------------------------------
void setup() {
  Serial.begin(115200);
  Serial.println("\n--- Final Multitasking Demo Started ---");
}

void loop() {
  // ทุกฟังก์ชันถูกเรียกอย่างต่อเนื่องและทำงานพร้อมกัน (Non-Blocking)
  
  say_hi_every_3_sec();

  say_hellop_every_5_sec();
  
  print_count(); 
}