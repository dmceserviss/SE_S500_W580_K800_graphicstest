#include "R61515.h"

// Таблица русских букв 5x7 (индексы: 0='Ё', 1='ё', 2..33='А'..'Я', 34..65='а'..'я')
static const uint8_t rusFont5x7[][5] = {
  {0x7C, 0x55, 0x54, 0x55, 0x44}, // 0: Ё
  {0x38, 0x55, 0x54, 0x55, 0x18}, // 1: ё
  {0x7E, 0x11, 0x11, 0x11, 0x7E}, // 2: А
  {0x7F, 0x49, 0x49, 0x49, 0x31}, // 3: Б
  {0x7F, 0x49, 0x49, 0x49, 0x36}, // 4: В
  {0x7F, 0x01, 0x01, 0x01, 0x03}, // 5: Г
  {0x60, 0x3E, 0x21, 0x3F, 0x60}, // 6: Д
  {0x7F, 0x49, 0x49, 0x49, 0x41}, // 7: Е
  {0x77, 0x08, 0x7F, 0x08, 0x77}, // 8: Ж
  {0x22, 0x41, 0x49, 0x49, 0x36}, // 9: З
  {0x7F, 0x10, 0x08, 0x04, 0x7F}, // 10: И
  {0x7C, 0x10, 0x09, 0x05, 0x7C}, // 11: Й
  {0x7F, 0x08, 0x14, 0x22, 0x41}, // 12: К
  {0x60, 0x3E, 0x01, 0x01, 0x7F}, // 13: Л
  {0x7F, 0x02, 0x0C, 0x02, 0x7F}, // 14: М
  {0x7F, 0x08, 0x08, 0x08, 0x7F}, // 15: Н
  {0x3E, 0x41, 0x41, 0x41, 0x3E}, // 16: О
  {0x7F, 0x01, 0x01, 0x01, 0x7F}, // 17: П
  {0x7F, 0x09, 0x09, 0x09, 0x06}, // 18: Р
  {0x3E, 0x41, 0x41, 0x41, 0x22}, // 19: С
  {0x01, 0x01, 0x7F, 0x01, 0x01}, // 20: Т
  {0x27, 0x48, 0x48, 0x48, 0x3F}, // 21: У
  {0x0E, 0x11, 0x7F, 0x11, 0x0E}, // 22: Ф
  {0x63, 0x14, 0x08, 0x14, 0x63}, // 23: Х
  {0x3F, 0x20, 0x20, 0x3F, 0x60}, // 24: Ц
  {0x07, 0x08, 0x08, 0x08, 0x7F}, // 25: Ч
  {0x7F, 0x40, 0x7F, 0x40, 0x7F}, // 26: Ш
  {0x3F, 0x20, 0x3F, 0x20, 0x7F}, // 27: Щ
  {0x01, 0x7F, 0x48, 0x48, 0x30}, // 28: Ъ
  {0x7F, 0x48, 0x30, 0x00, 0x7F}, // 29: Ы
  {0x00, 0x7F, 0x48, 0x48, 0x30}, // 30: Ь
  {0x22, 0x41, 0x49, 0x49, 0x3E}, // 31: Э
  {0x7F, 0x08, 0x3E, 0x41, 0x3E}, // 32: Ю
  {0x46, 0x29, 0x19, 0x09, 0x7F}, // 33: Я
  {0x20, 0x54, 0x54, 0x54, 0x78}, // 34: а
  {0x3C, 0x4A, 0x4A, 0x49, 0x31}, // 35: б
  {0x7C, 0x54, 0x54, 0x28, 0x00}, // 36: в
  {0x7C, 0x04, 0x04, 0x04, 0x0C}, // 37: г
  {0x60, 0x38, 0x24, 0x3C, 0x60}, // 38: д
  {0x38, 0x54, 0x54, 0x54, 0x18}, // 39: е
  {0x6C, 0x10, 0x7C, 0x10, 0x6C}, // 40: ж
  {0x44, 0x44, 0x54, 0x54, 0x28}, // 41: з
  {0x7C, 0x20, 0x10, 0x08, 0x7C}, // 42: и
  {0x7C, 0x20, 0x11, 0x09, 0x7C}, // 43: й
  {0x7C, 0x10, 0x28, 0x44, 0x00}, // 44: к
  {0x40, 0x38, 0x04, 0x04, 0x7C}, // 45: л
  {0x7C, 0x08, 0x10, 0x08, 0x7C}, // 46: м
  {0x7C, 0x10, 0x10, 0x10, 0x7C}, // 47: н
  {0x38, 0x44, 0x44, 0x44, 0x38}, // 48: о
  {0x7C, 0x04, 0x04, 0x04, 0x7C}, // 49: п
  {0x7C, 0x14, 0x14, 0x14, 0x08}, // 50: р
  {0x38, 0x44, 0x44, 0x44, 0x28}, // 51: с
  {0x04, 0x04, 0x7C, 0x04, 0x04}, // 52: т
  {0x0C, 0x50, 0x50, 0x50, 0x3C}, // 53: у
  {0x18, 0x24, 0x7E, 0x24, 0x18}, // 54: ф
  {0x44, 0x28, 0x10, 0x28, 0x44}, // 55: х
  {0x3C, 0x20, 0x20, 0x3C, 0x60}, // 56: ц
  {0x0C, 0x10, 0x10, 0x10, 0x7C}, // 57: ч
  {0x7C, 0x40, 0x7C, 0x40, 0x7C}, // 58: ш
  {0x3C, 0x20, 0x3C, 0x20, 0x7C}, // 59: щ
  {0x04, 0x7C, 0x50, 0x50, 0x20}, // 60: ъ
  {0x7C, 0x50, 0x20, 0x00, 0x7C}, // 61: ы
  {0x00, 0x7C, 0x50, 0x50, 0x20}, // 62: ь
  {0x44, 0x44, 0x54, 0x54, 0x38}, // 63: э
  {0x7C, 0x10, 0x38, 0x44, 0x38}, // 64: ю
  {0x48, 0x54, 0x34, 0x14, 0x7C}  // 65: я
};

R61515::R61515() : Adafruit_GFX(240, 320) {}

inline void R61515::writeBus8(uint8_t data) {
  GPIOA->ODR = (GPIOA->ODR & 0xFF00) | data;
  WR_LOW();
  __NOP(); __NOP(); __NOP(); __NOP();
  WR_HIGH();
}

void R61515::writeReg(uint16_t index, uint16_t data) {
  CS_LOW();
  RS_LOW();
  writeBus8(index >> 8);
  writeBus8(index & 0xFF);
  RS_HIGH();
  writeBus8(data >> 8);
  writeBus8(data & 0xFF);
  CS_HIGH();
}

void R61515::begin(uint8_t displayType) {
  GPIOA->CRL = 0x33333333; // PA0-PA7 на выход (50 МГц)
  pinMode(PIN_RST, OUTPUT);
  pinMode(PIN_CS, OUTPUT);
  pinMode(PIN_RS, OUTPUT);
  pinMode(PIN_WR, OUTPUT);
  pinMode(PIN_RD, OUTPUT);
  CS_HIGH(); RS_HIGH(); WR_HIGH(); RD_HIGH();

  // Аппаратный сброс
  RST_LOW();  delay(10);
  RST_HIGH(); delay(10);

  // Общий запуск внутренних преобразователей питания
  writeReg(0x00, 0x0000);
  writeReg(0x07, 0x0001); delay(5);
  writeReg(0x17, 0x0001); delay(5);
  writeReg(0x10, 0x17B0);
  writeReg(0x11, 0x0007);
  writeReg(0x12, 0x011A);
  writeReg(0x13, 0x0F00);
  writeReg(0x15, 0x0000);
  writeReg(0x29, 0x0009);
  writeReg(0xFD, 0x0000); delay(5);
  writeReg(0x12, 0x013A); delay(50);
/*
    if (displayType == LCD_K800) {
    // Настройки для Sony Ericsson K800i / K790i (убрана зеркальность)
    writeReg(0x01, 0x0100);
    writeReg(0x02, 0x0700);
    writeReg(0x03, 0x1030);
    writeReg(0x08, 0x0202);
    writeReg(0x09, 0x0000);
    writeReg(0x0A, 0x0000);
    writeReg(0x0C, 0x0000);
    writeReg(0x0D, 0x0000);
    writeReg(0x60, 0xA700); // Инвертируем ось Gate (было 0x2700)
    writeReg(0x61, 0x0001);
    writeReg(0x6A, 0x0000);

    writeReg(0x07, 0x0021); delay(1);
    writeReg(0x07, 0x0061); delay(50);
    writeReg(0x07, 0x0133);
  
  } else {
    // Настройки для Sony Ericsson S500i / W580i
    if (displayType == LCD_S500_MIRROR) {
      writeReg(0x01, 0x0400);
      writeReg(0x60, 0xA700); // Зеркальный
    } else {
      writeReg(0x01, 0x0400);
      writeReg(0x60, 0x2700); // Обычный
    }

    writeReg(0x02, 0x0400);
    writeReg(0x03, 0x1030);
    writeReg(0x08, 0x0808);
    writeReg(0x09, 0x0000);
    writeReg(0x0A, 0x0000);
    writeReg(0x0C, 0x0000);
    writeReg(0x0D, 0x0000);
    writeReg(0x61, 0x0000);
    writeReg(0x6A, 0x0000);
    writeReg(0x90, 0x0010);
    writeReg(0x92, 0x0000);
    writeReg(0x93, 0x0000);

    writeReg(0x07, 0x0021); delay(1);
    writeReg(0x07, 0x0061); delay(50);
    writeReg(0x07, 0x0173);

    // Гамма-коррекция для S500i
    writeReg(0x30, 0x0707); writeReg(0x31, 0x0407);
    writeReg(0x32, 0x0203); writeReg(0x33, 0x0303);
    writeReg(0x34, 0x0303); writeReg(0x35, 0x0202);
    writeReg(0x36, 0x001F); writeReg(0x37, 0x0707);
    writeReg(0x38, 0x0407); writeReg(0x39, 0x0203);
    writeReg(0x3A, 0x0303); writeReg(0x3B, 0x0303);
    writeReg(0x3C, 0x0202); writeReg(0x3D, 0x001F);
  }
*/
  if (displayType == LCD_K800_NORM || displayType == LCD_K800_MIRROR) {
    // Настройки для Sony Ericsson K800i / K790i
    writeReg(0x01, 0x0100);
    writeReg(0x02, 0x0700);
    writeReg(0x03, 0x1030);
    writeReg(0x08, 0x0202);
    writeReg(0x09, 0x0000);
    writeReg(0x0A, 0x0000);
    writeReg(0x0C, 0x0000);
    writeReg(0x0D, 0x0000);

    // Выбор обычной или зеркальной развёртки для K800i
    if (displayType == LCD_K800_MIRROR) {
      writeReg(0x60, 0xA700); // Зеркальный K800i (тот, что заработал у вас)
    } else {
      writeReg(0x60, 0x2700); // Обычный K800i
    }

    writeReg(0x61, 0x0001);
    writeReg(0x6A, 0x0000);

    writeReg(0x07, 0x0021); delay(1);
    writeReg(0x07, 0x0061); delay(50);
    writeReg(0x07, 0x0133);
  } else {
    // Настройки для Sony Ericsson S500i / W580i
    writeReg(0x01, 0x0400);
    if (displayType == LCD_S500_MIRROR) {
      writeReg(0x60, 0xA700); // Зеркальный S500i / W580i
    } else {
      writeReg(0x60, 0x2700); // Обычный S500i / W580i
    }

    writeReg(0x02, 0x0400);
    writeReg(0x03, 0x1030);
    writeReg(0x08, 0x0808);
    writeReg(0x09, 0x0000);
    writeReg(0x0A, 0x0000);
    writeReg(0x0C, 0x0000);
    writeReg(0x0D, 0x0000);
    writeReg(0x61, 0x0000);
    writeReg(0x6A, 0x0000);
    writeReg(0x90, 0x0010);
    writeReg(0x92, 0x0000);
    writeReg(0x93, 0x0000);

    writeReg(0x07, 0x0021); delay(1);
    writeReg(0x07, 0x0061); delay(50);
    writeReg(0x07, 0x0173);

    // Гамма-коррекция для S500i
    writeReg(0x30, 0x0707); writeReg(0x31, 0x0407);
    writeReg(0x32, 0x0203); writeReg(0x33, 0x0303);
    writeReg(0x34, 0x0303); writeReg(0x35, 0x0202);
    writeReg(0x36, 0x001F); writeReg(0x37, 0x0707);
    writeReg(0x38, 0x0407); writeReg(0x39, 0x0203);
    writeReg(0x3A, 0x0303); writeReg(0x3B, 0x0303);
    writeReg(0x3C, 0x0202); writeReg(0x3D, 0x001F);
  }

  setRotation(0);
}

void R61515::setAddrWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1) {
  writeReg(0x50, x0);
  writeReg(0x51, x1);
  writeReg(0x52, y0);
  writeReg(0x53, y1);
  writeReg(0x20, x0);
  writeReg(0x21, y0);

  CS_LOW();
  RS_LOW();
  writeBus8(0x00);
  writeBus8(0x22);
  CS_HIGH();
}

void R61515::drawPixel(int16_t x, int16_t y, uint16_t color) {
  if ((x < 0) || (y < 0) || (x >= _width) || (y >= _height)) return;

  int16_t t;
  switch (rotation) {
    case 1: t = x; x = 239 - y; y = t; break;
    case 2: x = 239 - x; y = 319 - y; break;
    case 3: t = x; x = y; y = 319 - t; break;
  }

  setAddrWindow(x, y, x, y);

  CS_LOW();
  RS_HIGH();
  writeBus8(color >> 8);
  writeBus8(color & 0xFF);
  CS_HIGH();
}

void R61515::fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color) {
  if ((x >= _width) || (y >= _height) || (w <= 0) || (h <= 0)) return;
  if ((x + w - 1) >= _width)  w = _width - x;
  if ((y + h - 1) >= _height) h = _height - y;

  int16_t x1, y1, x2, y2;
  switch (rotation) {
    case 0: x1 = x; y1 = y; x2 = x + w - 1; y2 = y + h - 1; break;
    case 1: x1 = 239 - (y + h - 1); y1 = x; x2 = 239 - y; y2 = x + w - 1; break;
    case 2: x1 = 239 - (x + w - 1); y1 = 319 - (y + h - 1); x2 = 239 - x; y2 = 319 - y; break;
    case 3: x1 = y; y1 = 319 - (x + w - 1); x2 = y + h - 1; y2 = 319 - x; break;
  }

  setAddrWindow(x1, y1, x2, y2);

  CS_LOW();
  RS_HIGH();
  uint8_t hi = color >> 8;
  uint8_t lo = color & 0xFF;
  uint32_t count = (uint32_t)w * (uint32_t)h;

  while (count--) {
    writeBus8(hi);
    writeBus8(lo);
  }
  CS_HIGH();
}

void R61515::drawFastVLine(int16_t x, int16_t y, int16_t h, uint16_t color) {
  fillRect(x, y, 1, h, color);
}

void R61515::drawFastHLine(int16_t x, int16_t y, int16_t w, uint16_t color) {
  fillRect(x, y, w, 1, color);
}

void R61515::fillScreen(uint16_t color) {
  fillRect(0, 0, _width, _height, color);
}

void R61515::drawRusChar(int16_t x, int16_t y, uint8_t index, uint16_t color, uint16_t bg, uint8_t size) {
  if ((x >= _width) || (y >= _height) || ((x + 6 * size - 1) < 0) || ((y + 8 * size - 1) < 0)) return;

  for (int8_t i = 0; i < 5; i++) {
    uint8_t line = rusFont5x7[index][i];
    for (int8_t j = 0; j < 8; j++, line >>= 1) {
      if (line & 1) {
        if (size == 1) drawPixel(x + i, y + j, color);
        else fillRect(x + i * size, y + j * size, size, size, color);
      } else if (bg != color) {
        if (size == 1) drawPixel(x + i, y + j, bg);
        else fillRect(x + i * size, y + j * size, size, size, bg);
      }
    }
  }
  if (bg != color) {
    if (size == 1) drawFastVLine(x + 5, y, 8, bg);
    else fillRect(x + 5 * size, y, size, 8 * size, bg);
  }
}

void R61515::printRus(const char *str) {
  uint8_t prefix = 0;
  while (*str) {
    uint8_t c = (uint8_t)(*str++);

    if (c == 0xD0 || c == 0xD1) {
      prefix = c;
      continue;
    }

    if (prefix != 0) {
      int8_t rusIndex = -1;
      if (prefix == 0xD0) {
        if (c == 0x81) rusIndex = 0; // 'Ё'
        else if (c >= 0x90 && c <= 0xBF) rusIndex = 2 + (c - 0x90); // 'А'..'Я', 'а'..'п'
      } else if (prefix == 0xD1) {
        if (c == 0x91) rusIndex = 1; // 'ё'
        else if (c >= 0x80 && c <= 0x8F) rusIndex = 50 + (c - 0x80); // 'р'..'я'
      }
      prefix = 0;

      if (rusIndex >= 0) {
        if (wrap && ((cursor_x + textsize_x * 6) > _width)) {
          cursor_x = 0;
          cursor_y += textsize_y * 8;
        }
        drawRusChar(cursor_x, cursor_y, rusIndex, textcolor, textbgcolor, textsize_x);
        cursor_x += textsize_x * 6;
        continue;
      }
    }

    Adafruit_GFX::write(c);
  }
}

void R61515::printRus(const String &str) {
  printRus(str.c_str());
}

void R61515::printlnRus(const char *str) {
  printRus(str);
  Adafruit_GFX::write('\n');
}

void R61515::printlnRus(const String &str) {
  printRus(str.c_str());
  Adafruit_GFX::write('\n');
}

void R61515::drawRGBBitmapFast(int16_t x, int16_t y, const uint16_t *bitmap, int16_t w, int16_t h) {
  if ((x < 0) || (y < 0) || (x + w > _width) || (y + h > _height)) return;
  setAddrWindow(x, y, x + w - 1, y + h - 1);

  CS_LOW();
  RS_HIGH();
uint32_t count = (uint32_t)w * (uint32_t)h;
for (uint32_t i = 0; i < count; i++) {
uint16_t color = bitmap[i];
writeBus8(color >> 8);
writeBus8(color & 0xFF);
}
CS_HIGH();
}