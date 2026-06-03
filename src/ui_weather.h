#ifndef UI_WEATHER_H
#define UI_WEATHER_H

#include "display.h"
#include "serial_parser.h"

// 缓存上一次的值
static int lastHour = -1;
static int lastMinute = -1;
static int lastWeatherCode = -1;
static float lastWeatherTemp = -1;

const char* getWeatherDesc(int code) {
  if (code == 100) return "Sunny";
  if (code == 101) return "Cloudy";
  if (code == 102) return "Overcast";
  if (code == 103) return "Partly Cloudy";
  if (code >= 300 && code <= 312) return "Rain";
  if (code >= 400 && code <= 402) return "Snow";
  return "---";
}

const char* getWeekday(int wday) {
  const char* days[] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};
  if (wday >= 0 && wday <= 6) return days[wday];
  return "---";
}

void drawWeatherIcon(int cx, int cy, int code, int size) {
  if (code == 100) {
    displayFillCircle(cx, cy, size, COLOR_SUN);
    for (int i = 0; i < 8; i++) {
      float rad = i * 3.14159 / 4.0;
      int x1 = cx + cos(rad) * (size + 3);
      int y1 = cy + sin(rad) * (size + 3);
      int x2 = cx + cos(rad) * (size + 8);
      int y2 = cy + sin(rad) * (size + 8);
      displayDrawLine(x1, y1, x2, y2, COLOR_SUN);
    }
  } else if (code >= 101 && code <= 103) {
    displayFillCircle(cx - 6, cy + 4, size - 2, COLOR_SUN);
    displayFillCircle(cx + 4, cy - 2, size, COLOR_CLOUD);
    displayFillCircle(cx - 4, cy - 4, size - 2, COLOR_CLOUD);
  } else if (code >= 300 && code <= 312) {
    displayFillCircle(cx, cy - 4, size, COLOR_CLOUD);
    for (int i = -2; i <= 2; i++) {
      displayDrawLine(cx + i * 5, cy + size, cx + i * 5 - 2, cy + size + 8, COLOR_RAIN);
    }
  } else {
    displayFillCircle(cx, cy, size, COLOR_CLOUD);
  }
}

void drawWeatherPage() {
  bool timeChanged = (g_pcData.hour != lastHour || g_pcData.minute != lastMinute);
  bool weatherChanged = (g_pcData.weather_code != lastWeatherCode || g_pcData.weather_temp != lastWeatherTemp);

  // 只重绘变化的部分
  if (timeChanged) {
    // 清除时间区域
    displayFillRect(0, 35, SCREEN_W, 50, COLOR_BG);

    char timeStr[10];
    sprintf(timeStr, "%02d:%02d", g_pcData.hour, g_pcData.minute);
    int tw = strlen(timeStr) * 24;
    displayPrint(timeStr, (SCREEN_W - tw) / 2, 35, 4, COLOR_WHITE, COLOR_BG);

    char dateStr[24];
    sprintf(dateStr, "%d/%d %s", g_pcData.month, g_pcData.day, getWeekday(g_pcData.weekday));
    displayPrintCentered(dateStr, 75, 2, COLOR_GRAY, COLOR_BG);

    lastHour = g_pcData.hour;
    lastMinute = g_pcData.minute;
  }

  if (weatherChanged) {
    // 清除天气区域
    displayFillRect(20, 105, 200, 80, COLOR_BG);

    drawWeatherIcon(50, 135, g_pcData.weather_code, 12);

    char tempStr[12];
    sprintf(tempStr, "%d", (int)g_pcData.weather_temp);
    displayPrint(tempStr, 85, 115, 4, COLOR_WHITE, COLOR_BG);
    displayPrint("C", 85 + strlen(tempStr) * 24, 115, 2, COLOR_GRAY, COLOR_BG);

    displayPrintCentered(getWeatherDesc(g_pcData.weather_code), 158, 2, COLOR_GRAY, COLOR_BG);

    lastWeatherCode = g_pcData.weather_code;
    lastWeatherTemp = g_pcData.weather_temp;
  }
}

void initWeatherPage() {
  // 首次绘制 - 全屏
  displayClear();

  displayPrintCentered("Weather & Clock", 4, 2, COLOR_SUN, COLOR_BG);
  displayDrawFastHLine(0, 24, SCREEN_W, COLOR_SUN);

  char timeStr[10];
  sprintf(timeStr, "%02d:%02d", g_pcData.hour, g_pcData.minute);
  int tw = strlen(timeStr) * 24;
  displayPrint(timeStr, (SCREEN_W - tw) / 2, 35, 4, COLOR_WHITE, COLOR_BG);

  char dateStr[24];
  sprintf(dateStr, "%d/%d %s", g_pcData.month, g_pcData.day, getWeekday(g_pcData.weekday));
  displayPrintCentered(dateStr, 75, 2, COLOR_GRAY, COLOR_BG);

  displayDrawFastHLine(20, 100, SCREEN_W - 40, COLOR_DARK);

  drawWeatherIcon(50, 135, g_pcData.weather_code, 12);

  char tempStr[12];
  sprintf(tempStr, "%d", (int)g_pcData.weather_temp);
  displayPrint(tempStr, 85, 115, 4, COLOR_WHITE, COLOR_BG);
  displayPrint("C", 85 + strlen(tempStr) * 24, 115, 2, COLOR_GRAY, COLOR_BG);

  displayPrintCentered(getWeatherDesc(g_pcData.weather_code), 158, 2, COLOR_GRAY, COLOR_BG);

  displayDrawFastHLine(20, 180, SCREEN_W - 40, COLOR_DARK);

  char info[24];
  sprintf(info, "H:%d%%", (int)g_pcData.weather_humidity);
  displayPrint(info, 20, 190, 2, COLOR_WHITE, COLOR_BG);

  sprintf(info, "W:%dm/s", (int)g_pcData.weather_wind);
  displayPrint(info, 130, 190, 2, COLOR_WHITE, COLOR_BG);

  // 保存当前值
  lastHour = g_pcData.hour;
  lastMinute = g_pcData.minute;
  lastWeatherCode = g_pcData.weather_code;
  lastWeatherTemp = g_pcData.weather_temp;
}

#endif
