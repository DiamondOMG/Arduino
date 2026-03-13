// relay ใช้ขา 3.3v ในการขับ
// โค้ดทดสอบรีเลย์ ESP32 - เปิด 3 วินาที / ปิด 3 วินาที
#define RELAY_PIN 4   // เปลี่ยนขาได้ตามที่คุณต่อจริง ๆ

void setup() {
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);  // เริ่มต้นรีเลย์ปิด
  Serial.begin(115200);
  Serial.println("เริ่มทดสอบรีเลย์...");
  Serial.println("รีเลย์จะเปิดทุก 3 วินาที แล้วปิด 3 วินาที");
}

void loop() {
  digitalWrite(RELAY_PIN, HIGH);   // รีเลย์ดูดติด (เปิด)
  Serial.println("รีเลย์ เปิด (ON)");
  delay(3000);                     // รอ 3 วินาที

  digitalWrite(RELAY_PIN, LOW);    // รีเลย์ปล่อย (ปิด)
  Serial.println("รีเลย์ ปิด (OFF)");
  delay(3000);                     // รออีก 3 วินาที
}