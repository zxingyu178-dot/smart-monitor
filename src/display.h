#ifndef DISPLAY_H
#define DISPLAY_H

#include <Arduino.h>
#include <SPI.h>
#include <Arduino_ST7789.h>
#include <Adafruit_GFX.h>

#define SCREEN_W 240
#define SCREEN_H 240

// ESP32-C3 硬件 SPI 引脚 (FSPI)
// 如果你的硬件连接不同，请修改这里
#define TFT_SCLK  2   // FSPI CLK
#define TFT_MOSI  3   // FSPI MOSI
#define TFT_DC    4   // 数据/命令
#define TFT_RST   5   // 复位
#define TFT_BL    6   // 背光
#define TFT_CS    -1  // 片选（-1 表示不使用）

#define BLACK   0x0000
#define WHITE   0xFFFF
#define RED     0xF800
#define GREEN   0x07E0
#define BLUE    0x001F
#define CYAN    0x07FF
#define MAGENTA 0xF81F
#define YELLOW  0xFFE0

#define COLOR_BG       0x0000
#define COLOR_WHITE    0xFFFF
#define COLOR_BLACK    0x0000
#define COLOR_GRAY     0x8410
#define COLOR_DARK     0x2104
#define COLOR_CLAUDE       0xD4A5
#define COLOR_CLAUDE_LIGHT 0xFBE8
#define COLOR_CLAUDE_DARK  0x8200
#define COLOR_CPU      0x07FF
#define COLOR_RAM      0xFFE0
#define COLOR_GPU      0xF81F
#define COLOR_GOOD     0x07E0
#define COLOR_WARN     0xFFE0
#define COLOR_DANGER   0xF800
#define COLOR_SUN      0xFFE0
#define COLOR_RAIN     0x001F
#define COLOR_CLOUD    0xBDF7

extern Arduino_ST7789 tft;

void displayInit();
void displayClear();
void displayFillScreen(uint16_t color);
void displayDrawPixel(int16_t x, int16_t y, uint16_t color);
void displayDrawRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color);
void displayFillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color);
void displayDrawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint16_t color);
void displayDrawCircle(int16_t x0, int16_t y0, int16_t r, uint16_t color);
void displayFillCircle(int16_t x0, int16_t y0, int16_t r, uint16_t color);
void displayDrawRoundRect(int16_t x, int16_t y, int16_t w, int16_t h, int16_t r, uint16_t color);
void displayDrawFastVLine(int16_t x, int16_t y, int16_t h, uint16_t color);
void displayDrawFastHLine(int16_t x, int16_t y, int16_t w, uint16_t color);
void displayPrint(const char* text, int16_t x, int16_t y, uint8_t size, uint16_t color, uint16_t bg = 0x0000);
int16_t displayPrintCentered(const char* text, int16_t y, uint8_t size, uint16_t color, uint16_t bg = 0x0000);
void displayDrawProgressBar(int16_t x, int16_t y, int16_t w, int16_t h, float pct, uint16_t color);

// 快速刷新控制
void displayEnableFastRefresh(bool enable);
bool displayIsFastRefreshEnabled();

#endif
