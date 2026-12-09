#include "R61515.h"

R61515 tft;

// --- СТАНДАРТНЫЕ ТЕСТЫ ADAFRUIT_GFX ---

void testFillScreen() {
  tft.fillScreen(BLACK);
  tft.fillScreen(RED);
  tft.fillScreen(GREEN);
  tft.fillScreen(BLUE);
  tft.fillScreen(BLACK);
}

void testText() {
  tft.fillScreen(BLACK);
  tft.setCursor(0, 0);
  tft.setTextColor(WHITE);  tft.setTextSize(1);
  tft.println("Hello World!");
  tft.setTextColor(YELLOW); tft.setTextSize(2);
  tft.println(1234.56);
  tft.setTextColor(RED);    tft.setTextSize(3);
  tft.println(0xDEADBEEF, HEX);
  tft.println();
  tft.setTextColor(GREEN);
  tft.setTextSize(5);
  tft.println("Groop");
  tft.setTextSize(2);
  tft.println("I implore thee,");
  tft.setTextSize(1);
  tft.println("my foonting turlingdromes.");
  tft.println("And hooptiously drangle me");
  tft.println("with crinkly bindlewurdles,");
  tft.println("Or I will rend thee");
  tft.println("in the gobberwarts");
  tft.println("with my blurglecruncheon,");
  tft.println("see if I don't!");
  tft.println();
  tft.setTextColor(CYAN);
  tft.setTextSize(2);
  tft.printlnRus("SE K800i Тест ОК!");
}

void testLines(uint16_t color) {
  int x1, y1, x2, y2;
  int w = tft.width();
  int h = tft.height();

  tft.fillScreen(BLACK);
  x1 = y1 = 0;
  y2 = h - 1;
  for (x2 = 0; x2 < w; x2 += 6) tft.drawLine(x1, y1, x2, y2, color);
  x2 = w - 1;
  for (y2 = 0; y2 < h; y2 += 6) tft.drawLine(x1, y1, x2, y2, color);

  tft.fillScreen(BLACK);
  x1 = w - 1;
  y1 = 0;
  y2 = h - 1;
  for (x2 = 0; x2 < w; x2 += 6) tft.drawLine(x1, y1, x2, y2, color);
  x2 = 0;
  for (y2 = 0; y2 < h; y2 += 6) tft.drawLine(x1, y1, x2, y2, color);

  tft.fillScreen(BLACK);
  x1 = 0;
  y1 = h - 1;
  y2 = 0;
  for (x2 = 0; x2 < w; x2 += 6) tft.drawLine(x1, y1, x2, y2, color);
  x2 = w - 1;
  for (y2 = 0; y2 < h; y2 += 6) tft.drawLine(x1, y1, x2, y2, color);

  tft.fillScreen(BLACK);
  x1 = w - 1;
  y1 = h - 1;
  y2 = 0;
  for (x2 = 0; x2 < w; x2 += 6) tft.drawLine(x1, y1, x2, y2, color);
  x2 = 0;
  for (y2 = 0; y2 < h; y2 += 6) tft.drawLine(x1, y1, x2, y2, color);
}

void testFastLines(uint16_t color1, uint16_t color2) {
  int x, y;
  int w = tft.width();
  int h = tft.height();

  tft.fillScreen(BLACK);
  for (y = 0; y < h; y += 5) tft.drawFastHLine(0, y, w, color1);
  for (x = 0; x < w; x += 5) tft.drawFastVLine(x, 0, h, color2);
}

void testRects(uint16_t color) {
  int n, i, i2;
  int cx = tft.width()  / 2;
  int cy = tft.height() / 2;

  tft.fillScreen(BLACK);
  n = (tft.width() < tft.height()) ? tft.width() : tft.height();
  for (i = 2; i < n; i += 6) {
    i2 = i / 2;
    tft.drawRect(cx - i2, cy - i2, i, i, color);
  }
}

void testFilledRects(uint16_t color1, uint16_t color2) {
  int n, i, i2;
  int cx = tft.width()  / 2 - 1;
  int cy = tft.height() / 2 - 1;

  tft.fillScreen(BLACK);
  n = (tft.width() < tft.height()) ? tft.width() : tft.height();
  for (i = n; i > 0; i -= 6) {
    i2 = i / 2;
    tft.fillRect(cx - i2, cy - i2, i, i, color1);
    tft.drawRect(cx - i2, cy - i2, i, i, color2);
  }
}

void testFilledCircles(uint8_t radius, uint16_t color) {
  int x, y;
  int w = tft.width();
  int h = tft.height();
  int r2 = radius * 2;

  tft.fillScreen(BLACK);
  for (x = radius; x < w; x += r2) {
    for (y = radius; y < h; y += r2) {
      tft.fillCircle(x, y, radius, color);
    }
  }
}

void testCircles(uint8_t radius, uint16_t color) {
  int x, y;
  int r2 = radius * 2;
  int w = tft.width()  + radius;
  int h = tft.height() + radius;

  for (x = 0; x < w; x += r2) {
    for (y = 0; y < h; y += r2) {
      tft.drawCircle(x, y, radius, color);
    }
  }
}

void testTriangles() {
  int n, i;
  int cx = tft.width()  / 2 - 1;
  int cy = tft.height() / 2 - 1;

  tft.fillScreen(BLACK);
  n = (cx < cy) ? cx : cy;
  for (i = 0; i < n; i += 5) {
    tft.drawTriangle(
      cx    , cy - i,
      cx - i, cy + i,
      cx + i, cy + i,
      tft.color565(0, 0, i));
  }
}

void testFilledTriangles() {
  int i;
  int cx = tft.width()  / 2 - 1;
  int cy = tft.height() / 2 - 1;

  tft.fillScreen(BLACK);
  int start = (cx < cy) ? cx : cy;
  for (i = start; i > 10; i -= 5) {
    tft.fillTriangle(cx, cy - i, cx - i, cy + i, cx + i, cy + i,
      tft.color565(0, i, i));
    tft.drawTriangle(cx, cy - i, cx - i, cy + i, cx + i, cy + i,
      tft.color565(i, i, 0));
  }
}

void testRoundRects() {
  int w, i, i2;
  int cx = tft.width()  / 2 - 1;
  int cy = tft.height() / 2 - 1;

  tft.fillScreen(BLACK);
  w = (tft.width() < tft.height()) ? tft.width() : tft.height();
  for (i = 0; i < w; i += 6) {
    i2 = i / 2;
    tft.drawRoundRect(cx - i2, cy - i2, i, i, i / 8, tft.color565(i, 0, 0));
  }
}

void testFilledRoundRects() {
  int i, i2;
  int cx = tft.width()  / 2 - 1;
  int cy = tft.height() / 2 - 1;

  tft.fillScreen(BLACK);
  int start = (tft.width() < tft.height()) ? tft.width() : tft.height();
  for (i = start; i > 20; i -= 6) {
    i2 = i / 2;
    tft.fillRoundRect(cx - i2, cy - i2, i, i, i / 8, tft.color565(0, i, 0));
  }
}

// --- ЗАПУСК ТЕСТОВ ---

void setup() {
  Serial.begin(115200);
  
  // Раскомментируйте нужный дисплей:
  // tft.begin(LCD_S500_NORM);   // S500i / W580i обычный
  tft.begin(LCD_S500_MIRROR); // S500i / W580i зеркальный
  // tft.begin(LCD_K800_NORM);   // K800i / K790i обычный
  //tft.begin(LCD_K800_MIRROR);    // K800i / K790i зеркальный

  Serial.println("--- Старт теста Adafruit_GFX на SE K800i ---");

  testFillScreen();
  delay(500);

  testText();
  delay(2000);

  testLines(CYAN);
  delay(500);

  testFastLines(RED, BLUE);
  delay(500);

  testRects(GREEN);
  delay(500);

  testFilledRects(YELLOW, MAGENTA);
  delay(500);

  testFilledCircles(10, MAGENTA);
  testCircles(10, WHITE);
  delay(500);

  testTriangles();
  delay(500);

  testFilledTriangles();
  delay(500);

  testRoundRects();
  delay(500);

  testFilledRoundRects();
  delay(500);

  Serial.println("--- Все тесты завершены! ---");
}

void loop() {
  // Проверка текста во всех 4 ориентациях экрана (0..3)
  for (uint8_t rotation = 0; rotation < 4; rotation++) {
    tft.setRotation(rotation);
    testText();
    delay(1500);
  }
}
