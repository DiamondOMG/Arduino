#include "display.h"

LGFX_ST7735 lcd;
LGFX_Sprite sprite(&lcd);

void display_init() {
  lcd.init();
  lcd.setRotation(0); // Portrait (128x160)
  sprite.setPsram(true);
  sprite.createSprite(lcd.width(), lcd.height());
  lcd.startWrite();
}
