#ifndef UI_PERF_H
#define UI_PERF_H

#include "display.h"
#include "serial_parser.h"

// 缓存上一次的值，用于局部刷新
static float lastCpuUsage = -1;
static float lastRamUsage = -1;
static float lastGpuUsage = -1;
static float lastCpuTemp = -1;
static float lastGpuTemp = -1;

uint16_t pctColor(float pct) {
  if (pct < 50) return COLOR_GOOD;
  if (pct < 80) return COLOR_WARN;
  return COLOR_DANGER;
}

// 弧形仪表盘
void drawArcGauge(int cx, int cy, int r, float pct, uint16_t color, const char* label, const char* value) {
  // 背景弧（深灰）
  for (int a = -225; a < 45; a += 2) {
    float rad = a * 3.14159 / 180.0;
    int x1 = cx + cos(rad) * (r - 2);
    int y1 = cy + sin(rad) * (r - 2);
    int x2 = cx + cos(rad) * (r + 2);
    int y2 = cy + sin(rad) * (r + 2);
    displayDrawLine(x1, y1, x2, y2, COLOR_DARK);
  }
  // 填充弧
  int endAngle = -225 + (int)(pct * 2.7);
  for (int a = -225; a < endAngle; a += 2) {
    float rad = a * 3.14159 / 180.0;
    int x1 = cx + cos(rad) * (r - 2);
    int y1 = cy + sin(rad) * (r - 2);
    int x2 = cx + cos(rad) * (r + 2);
    int y2 = cy + sin(rad) * (r + 2);
    displayDrawLine(x1, y1, x2, y2, color);
  }
  // 中心大数字
  int vw = strlen(value) * 16;
  displayPrint(value, cx - vw / 2, cy - 12, 2, color, COLOR_BG);
  // 标签
  int lw = strlen(label) * 12;
  displayPrint(label, cx - lw / 2, cy + 8, 2, COLOR_GRAY, COLOR_BG);
}

// 清除仪表盘区域
void clearGaugeArea(int cx, int cy, int r) {
  displayFillRect(cx - r - 10, cy - r - 10, (r + 10) * 2, (r + 10) * 2, COLOR_BG);
}

void drawPerfPage() {
  // 检查是否有变化
  bool cpuChanged = (g_pcData.cpu_usage != lastCpuUsage);
  bool ramChanged = (g_pcData.ram_usage != lastRamUsage);
  bool gpuChanged = (g_pcData.gpu_usage != lastGpuUsage);
  bool tempChanged = (g_pcData.cpu_temp != lastCpuTemp || g_pcData.gpu_temp != lastGpuTemp);

  // 只重绘变化的部分
  if (cpuChanged) {
    clearGaugeArea(70, 70, 35);
    char val[8];
    sprintf(val, "%d%%", (int)g_pcData.cpu_usage);
    drawArcGauge(70, 70, 35, g_pcData.cpu_usage, pctColor(g_pcData.cpu_usage), "CPU", val);
    lastCpuUsage = g_pcData.cpu_usage;
  }

  if (ramChanged) {
    clearGaugeArea(170, 70, 35);
    char val[8];
    sprintf(val, "%d%%", (int)g_pcData.ram_usage);
    drawArcGauge(170, 70, 35, g_pcData.ram_usage, pctColor(g_pcData.ram_usage), "RAM", val);
    lastRamUsage = g_pcData.ram_usage;
  }

  if (gpuChanged) {
    clearGaugeArea(120, 155, 35);
    char val[8];
    sprintf(val, "%d%%", (int)g_pcData.gpu_usage);
    drawArcGauge(120, 155, 35, g_pcData.gpu_usage, pctColor(g_pcData.gpu_usage), "GPU", val);
    lastGpuUsage = g_pcData.gpu_usage;
  }

  if (tempChanged) {
    displayFillRect(20, 200, 200, 40, COLOR_BG);
    char info[32];
    if (g_pcData.cpu_temp > 0 && g_pcData.gpu_temp > 0) {
      sprintf(info, "CPU:%dC GPU:%dC", (int)g_pcData.cpu_temp, (int)g_pcData.gpu_temp);
    } else {
      sprintf(info, "---");
    }
    displayPrintCentered(info, 205, 2, COLOR_WHITE, COLOR_BG);
    lastCpuTemp = g_pcData.cpu_temp;
    lastGpuTemp = g_pcData.gpu_temp;
  }
}

void initPerfPage() {
  // 首次绘制 - 全屏
  displayClear();

  // 标题
  displayPrintCentered("PC Monitor", 4, 2, COLOR_CPU, COLOR_BG);
  displayDrawFastHLine(0, 24, SCREEN_W, COLOR_CPU);

  char val[8];

  // CPU
  sprintf(val, "%d%%", (int)g_pcData.cpu_usage);
  drawArcGauge(70, 70, 35, g_pcData.cpu_usage, pctColor(g_pcData.cpu_usage), "CPU", val);

  // RAM
  sprintf(val, "%d%%", (int)g_pcData.ram_usage);
  drawArcGauge(170, 70, 35, g_pcData.ram_usage, pctColor(g_pcData.ram_usage), "RAM", val);

  // GPU
  sprintf(val, "%d%%", (int)g_pcData.gpu_usage);
  drawArcGauge(120, 155, 35, g_pcData.gpu_usage, pctColor(g_pcData.gpu_usage), "GPU", val);

  // 温度
  char info[32];
  if (g_pcData.cpu_temp > 0 && g_pcData.gpu_temp > 0) {
    sprintf(info, "CPU:%dC GPU:%dC", (int)g_pcData.cpu_temp, (int)g_pcData.gpu_temp);
  } else {
    sprintf(info, "---");
  }
  displayPrintCentered(info, 205, 2, COLOR_WHITE, COLOR_BG);

  // GPU 型号
  if (strlen(g_pcData.gpu_name) > 0) {
    char name[20];
    strncpy(name, g_pcData.gpu_name, 19);
    name[19] = '\0';
    displayPrintCentered(name, 228, 1, COLOR_GRAY, COLOR_BG);
  }

  // 保存当前值
  lastCpuUsage = g_pcData.cpu_usage;
  lastRamUsage = g_pcData.ram_usage;
  lastGpuUsage = g_pcData.gpu_usage;
  lastCpuTemp = g_pcData.cpu_temp;
  lastGpuTemp = g_pcData.gpu_temp;
}

#endif
