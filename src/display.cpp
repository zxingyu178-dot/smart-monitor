#include "display.h"

// 使用软件 SPI（你的硬件没有 CS 引脚）
Arduino_ST7789 tft = Arduino_ST7789(TFT_DC, TFT_RST, TFT_MOSI, TFT_SCLK);

void displayInit() {
  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, HIGH);

  // 初始化
  tft.init(SCREEN_W, SCREEN_H);
  tft.setRotation(0);
}

void displayClear() {
  // 快速清屏 - 使用批量写入
  tft.fillScreen(BLACK);
}

void displayFillScreen(uint16_t c) { tft.fillScreen(c); }
void displayDrawPixel(int16_t x, int16_t y, uint16_t c) { tft.drawPixel(x, y, c); }
void displayFillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t c) { tft.fillRect(x, y, w, h, c); }
void displayDrawRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t c) { tft.drawRect(x, y, w, h, c); }
void displayDrawFastVLine(int16_t x, int16_t y, int16_t h, uint16_t c) { tft.drawFastVLine(x, y, h, c); }
void displayDrawFastHLine(int16_t x, int16_t y, int16_t w, uint16_t c) { tft.drawFastHLine(x, y, w, c); }
void displayDrawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint16_t c) { tft.drawLine(x0, y0, x1, y1, c); }
void displayDrawCircle(int16_t x0, int16_t y0, int16_t r, uint16_t c) { tft.drawCircle(x0, y0, r, c); }
void displayFillCircle(int16_t x0, int16_t y0, int16_t r, uint16_t c) { tft.fillCircle(x0, y0, r, c); }
void displayDrawRoundRect(int16_t x, int16_t y, int16_t w, int16_t h, int16_t r, uint16_t c) { tft.drawRoundRect(x, y, w, h, r, c); }

void displayPrint(const char* text, int16_t x, int16_t y, uint8_t sz, uint16_t c, uint16_t bg) {
  tft.setTextSize(sz);
  tft.setTextColor(c, bg);
  tft.setCursor(x, y);
  tft.print(text);
}

int16_t displayPrintCentered(const char* text, int16_t y, uint8_t sz, uint16_t c, uint16_t bg) {
  tft.setTextSize(sz);
  tft.setTextColor(c, bg);
  int16_t w = strlen(text) * 6 * sz;
  int16_t x = (SCREEN_W - w) / 2;
  tft.setCursor(x, y);
  tft.print(text);
  return x;
}

void displayDrawProgressBar(int16_t x, int16_t y, int16_t w, int16_t h, float pct, uint16_t c) {
  tft.drawRoundRect(x, y, w, h, h/2, COLOR_DARK);
  tft.fillRect(x+h/2, y, w-h, h, COLOR_DARK);
  int16_t fw = (int16_t)(w * pct / 100.0f);
  if(fw > h) {
    tft.drawRoundRect(x, y, fw, h, h/2, c);
    tft.fillRect(x+h/2, y, fw-h, h, c);
  } else if(fw > 0) {
    tft.fillCircle(x+h/2, y+h/2, h/2, c);
  }
}
