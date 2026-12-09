#ifndef R61515_H
#define R61515_H

#include <Arduino.h>
#include <Adafruit_GFX.h>

// Назначение управляющих пинов на порту B (STM32 Blue Pill)
#define PIN_RST PB0
#define PIN_CS  PB1
#define PIN_RS  PB10
#define PIN_WR  PB11
#define PIN_RD  PB12

// Макросы быстрого управления выводами STM32F103
#define CS_LOW()   GPIOB->BRR  = (1 << 1)
#define CS_HIGH()  GPIOB->BSRR = (1 << 1)
#define RS_LOW()   GPIOB->BRR  = (1 << 10)
#define RS_HIGH()  GPIOB->BSRR = (1 << 10)
#define WR_LOW()   GPIOB->BRR  = (1 << 11)
#define WR_HIGH()  GPIOB->BSRR = (1 << 11)
#define RD_LOW()   GPIOB->BRR  = (1 << 12)
#define RD_HIGH()  GPIOB->BSRR = (1 << 12)
#define RST_LOW()  GPIOB->BRR  = (1 << 0)
#define RST_HIGH() GPIOB->BSRR = (1 << 0)

// Базовые цвета RGB565
#define BLACK   0x0000
#define BLUE    0x001F
#define RED     0xF800
#define GREEN   0x07E0
#define CYAN    0x07FF
#define MAGENTA 0xF81F
#define YELLOW  0xFFE0
#define WHITE   0xFFFF

// Типы поддерживаемых дисплеев Sony Ericsson
enum SE_DisplayType {
  LCD_S500_NORM = 0,   // S500i / W580i (обычный)
  LCD_S500_MIRROR = 1, // S500i / W580i (зеркальный)
  LCD_K800_NORM = 2,   // K800i / K790i (обычный)
  LCD_K800_MIRROR = 3  // K800i / K790i (зеркальный)
};

class R61515 : public Adafruit_GFX {
public:
  R61515();

  // Запуск с выбором модели дисплея (по умолчанию LCD_S500_NORM)
  void begin(uint8_t displayType = LCD_S500_NORM);

  void drawPixel(int16_t x, int16_t y, uint16_t color) override;
  void fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color) override;
  void drawFastVLine(int16_t x, int16_t y, int16_t h, uint16_t color) override;
  void drawFastHLine(int16_t x, int16_t y, int16_t w, uint16_t color) override;
  void fillScreen(uint16_t color) override;

  uint16_t color565(uint8_t r, uint8_t g, uint8_t b) {
    return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
  }

  void printRus(const char *str);
  void printRus(const String &str);
  void printlnRus(const char *str);
  void printlnRus(const String &str);

  void drawRGBBitmapFast(int16_t x, int16_t y, const uint16_t *bitmap, int16_t w, int16_t h);

private:
  void drawRusChar(int16_t x, int16_t y, uint8_t index, uint16_t color, uint16_t bg, uint8_t size);
  inline void writeBus8(uint8_t data);
  void writeReg(uint16_t index, uint16_t data);
  void setAddrWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);
};

#endif
