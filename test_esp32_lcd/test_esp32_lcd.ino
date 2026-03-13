#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>

// ESP32 ธรรมดา (VSPI default pins)
#define TFT_SCLK 18
#define TFT_MOSI 23
#define TFT_CS    5
#define TFT_DC    2
#define TFT_RST   4

Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_MOSI, TFT_SCLK, TFT_RST);

void setup() {
  Serial.begin(115200);
  Serial.println("Starting LCD Test (ESP32)...");

  tft.initR(INITR_GREENTAB);
  tft.setRotation(0);
  tft.fillScreen(ST77XX_BLACK);
  
  Serial.println("LCD Initialized!");

  tft.setTextSize(2);
  tft.setTextColor(ST77XX_GREEN);
  tft.setCursor(10, 30);
  tft.println("HELLO!");

  tft.setTextColor(ST77XX_YELLOW);
  tft.setCursor(10, 60);
  tft.println("LCD OK");

  tft.setTextColor(ST77XX_RED);
  tft.setCursor(10, 90);
  tft.println("ESP32");
}

void loop() {
  // สลับสีพื้นหลังทุก 2 วินาที
  static int c = 0;
  uint16_t colors[] = {ST77XX_RED, ST77XX_GREEN, ST77XX_BLUE, ST77XX_BLACK};
  
  tft.drawRect(0, 0, 128, 160, colors[c % 4]);
  c++;
  
  Serial.println("Running...");
  delay(2000);
}
