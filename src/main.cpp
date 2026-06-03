#include <Arduino.h>
#include <OneButton.h>
#include "display.h"
#include "serial_parser.h"
#include "ui_claude.h"
#include "ui_perf.h"
#include "ui_weather.h"

#define BTN_PAGE 9

int currentPage = 0;
#define PAGE_COUNT 3

OneButton btnPage(BTN_PAGE, true);

char serialBuf[512];
int serialIdx = 0;

unsigned long lastRefresh = 0;
#define REFRESH_INTERVAL 500  // 从 2000ms 降到 500ms，更流畅
bool needRedraw = true;
bool needFullRedraw = true;  // 新增：是否需要全屏重绘

void nextPage() {
  currentPage = (currentPage + 1) % PAGE_COUNT;
  needFullRedraw = true;  // 切换页面时全屏重绘
  needRedraw = true;
}

void refreshPage() {
  if (!needRedraw) return;
  needRedraw = false;

  // 如果需要全屏重绘，调用 init 函数
  if (needFullRedraw) {
    needFullRedraw = false;
    switch (currentPage) {
      case 0: initClaudePage(); break;
      case 1: initPerfPage(); break;
      case 2: initWeatherPage(); break;
    }
  } else {
    // 只重绘变化的部分
    switch (currentPage) {
      case 0: drawClaudePage(); break;
      case 1: drawPerfPage(); break;
      case 2: drawWeatherPage(); break;
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);  // 减少启动延迟

  displayInit();
  initData();
  btnPage.attachClick(nextPage);

  // 测试数据
  strcpy(g_pcData.claude_state, "typing");
  strcpy(g_pcData.claude_task, "Coding...");
  g_pcData.claude_progress = 65;
  g_pcData.cpu_usage = 45;
  g_pcData.cpu_temp = 62;
  g_pcData.ram_usage = 68;
  g_pcData.gpu_usage = 30;
  g_pcData.gpu_temp = 45;
  strcpy(g_pcData.gpu_name, "RTX 3060");
  strcpy(g_pcData.weather_city, "Beijing");
  g_pcData.weather_code = 100;
  g_pcData.weather_temp = 25;
  g_pcData.weather_humidity = 60;
  g_pcData.weather_wind = 3;
  g_pcData.hour = 14;
  g_pcData.minute = 30;
  g_pcData.month = 5;
  g_pcData.day = 31;
  g_pcData.weekday = 6;
  g_pcData.valid = true;

  delay(500);
  initClaudePage();
  lastRefresh = millis();
}

void loop() {
  btnPage.tick();

  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      if (serialIdx > 0) {
        serialBuf[serialIdx] = '\0';
        if (parsePCData(serialBuf)) {
          needRedraw = true;
          needFullRedraw = false;  // 数据更新不需要全屏重绘
        }
        serialIdx = 0;
      }
    } else if (serialIdx < sizeof(serialBuf) - 1) {
      serialBuf[serialIdx++] = c;
    }
  }

  if (millis() - lastRefresh >= REFRESH_INTERVAL) {
    lastRefresh = millis();
    if (currentPage == 0) {
      updateClaudeAnimation();
      needRedraw = true;
    }
    refreshPage();
  }
}
