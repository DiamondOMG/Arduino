#pragma once
#include <LovyanGFX.hpp>

class LGFX_ST7735 : public lgfx::LGFX_Device {
  lgfx::Panel_ST7735S _panel;
  lgfx::Bus_SPI _bus;
public:
  LGFX_ST7735(void) {
    {
      auto cfg = _bus.config();
      cfg.spi_host = SPI2_HOST;
      cfg.spi_mode = 0;
      cfg.freq_write = 27000000;
      cfg.pin_sclk = 12;
      cfg.pin_mosi = 11;
      cfg.pin_miso = -1;
      cfg.pin_dc   = 9;
      _bus.config(cfg);
      _panel.setBus(&_bus);
    }
    {
      auto cfg = _panel.config();
      cfg.pin_cs       = 13;
      cfg.pin_rst      = 10;
      cfg.panel_width  = 128;
      cfg.panel_height = 160;
      cfg.offset_x     = 0;
      cfg.offset_y     = 0;
      cfg.invert       = false;
      cfg.rgb_order    = true;  // แก้สี R↔B สลับ (ST7735S ใช้ RGB)
      _panel.config(cfg);
    }
    setPanel(&_panel);
  }
};

extern LGFX_ST7735 lcd;
extern LGFX_Sprite sprite;

void display_init();
