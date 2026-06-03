#ifndef UI_CLAUDE_H
#define UI_CLAUDE_H

#include "display.h"
#include "serial_parser.h"

// Claude 表情 16x16
static const uint8_t face_happy[32] PROGMEM = {
  0,0, 28,120, 62,252, 127,254, 119,126, 247,255, 255,255, 255,255,
  255,255, 127,254, 127,254, 62,252, 31,248, 15,240, 7,224, 1,128,
};
static const uint8_t face_thinking[32] PROGMEM = {
  0,0, 28,120, 62,252, 127,254, 127,254, 239,247, 223,253, 255,255,
  255,255, 127,254, 127,254, 62,252, 31,248, 15,240, 7,224, 1,128,
};
static const uint8_t face_typing[32] PROGMEM = {
  0,0, 28,120, 62,252, 127,254, 127,254, 255,255, 247,255, 255,255,
  255,255, 127,254, 127,254, 62,252, 31,248, 15,240, 7,224, 1,128,
};
static const uint8_t face_sleeping[32] PROGMEM = {
  0,0, 28,120, 62,252, 127,254, 127,254, 255,255, 199,227, 255,255,
  255,255, 127,254, 127,254, 62,252, 31,248, 15,240, 7,224, 1,128,
};

static unsigned long lastBlink = 0;
static bool isBlinking = false;
static char lastState[32] = "";
static int lastProgress = -1;

struct StateInfo {
  const char* name;
  uint16_t color;
};

StateInfo getStateInfo(const char* state) {
  if (strcmp(state, "thinking") == 0) return {"Thinking", COLOR_WARN};
  if (strcmp(state, "typing") == 0) return {"Typing", COLOR_GOOD};
  if (strcmp(state, "sleeping") == 0) return {"Sleeping", COLOR_GPU};
  return {"Idle", COLOR_GRAY};
}

void drawStatusLight(int cx, int cy, int r, uint16_t color) {
  displayFillCircle(cx, cy, r, color);
  displayDrawCircle(cx, cy, r, WHITE);
  displayFillCircle(cx - r / 3, cy - r / 3, r / 3, WHITE);
}

void drawClaudeFace(int cx, int cy, const uint8_t* face, int scale) {
  int startX = cx - (16 * scale) / 2;
  int startY = cy - (16 * scale) / 2;
  for (int y = 0; y < 16; y++) {
    for (int x = 0; x < 16; x++) {
      int byteIdx = y * 2 + (x / 8);
      int bitIdx = 7 - (x % 8);
      bool pixel = (pgm_read_byte(&face[byteIdx]) >> bitIdx) & 1;
      if (pixel) {
        bool isEye = (x >= 4 && x <= 5 && y >= 5 && y <= 6) ||
                     (x >= 10 && x <= 11 && y >= 5 && y <= 6);
        uint16_t color = isEye ? COLOR_BLACK : COLOR_CLAUDE;
        displayFillRect(startX + x * scale, startY + y * scale, scale, scale, color);
      }
    }
  }
}

// 清除脸部区域
void clearFaceArea() {
  displayFillRect(40, 30, 160, 80, COLOR_BG);
}

void drawClaudePage() {
  // 检查是否需要全屏重绘
  bool stateChanged = (strcmp(g_pcData.claude_state, lastState) != 0);
  bool progressChanged = (g_pcData.claude_progress != lastProgress);

  if (stateChanged || progressChanged) {
    // 只重绘变化的部分
    if (stateChanged) {
      clearFaceArea();

      const uint8_t* face = face_happy;
      if (strcmp(g_pcData.claude_state, "thinking") == 0) face = face_thinking;
      else if (strcmp(g_pcData.claude_state, "typing") == 0) face = face_typing;
      else if (strcmp(g_pcData.claude_state, "sleeping") == 0) face = face_sleeping;

      drawClaudeFace(120, 70, face, 5);

      StateInfo info = getStateInfo(g_pcData.claude_state);
      drawStatusLight(40, 125, 8, info.color);
      displayPrint(info.name, 55, 118, 2, info.color, COLOR_BG);

      strncpy(lastState, g_pcData.claude_state, sizeof(lastState));
    }

    if (progressChanged) {
      // 只重绘进度条区域
      displayFillRect(20, 175, 200, 30, COLOR_BG);

      if (g_pcData.claude_progress > 0) {
        displayDrawProgressBar(20, 175, 200, 14, g_pcData.claude_progress, COLOR_CLAUDE);
        char progStr[24];
        sprintf(progStr, "%d%%", g_pcData.claude_progress);
        displayPrintCentered(progStr, 195, 1, COLOR_CLAUDE_LIGHT, COLOR_BG);
      }

      lastProgress = g_pcData.claude_progress;
    }
  }
}

void initClaudePage() {
  // 首次绘制 - 全屏
  displayClear();

  displayPrintCentered("Claude Monitor", 4, 2, COLOR_CLAUDE, COLOR_BG);
  displayDrawFastHLine(0, 24, SCREEN_W, COLOR_CLAUDE);

  const uint8_t* face = face_happy;
  if (strcmp(g_pcData.claude_state, "thinking") == 0) face = face_thinking;
  else if (strcmp(g_pcData.claude_state, "typing") == 0) face = face_typing;
  else if (strcmp(g_pcData.claude_state, "sleeping") == 0) face = face_sleeping;

  drawClaudeFace(120, 70, face, 5);

  StateInfo info = getStateInfo(g_pcData.claude_state);
  drawStatusLight(40, 125, 8, info.color);
  displayPrint(info.name, 55, 118, 2, info.color, COLOR_BG);

  char taskShort[18];
  strncpy(taskShort, g_pcData.claude_task, 17);
  taskShort[17] = '\0';
  displayPrintCentered(taskShort, 150, 2, COLOR_WHITE, COLOR_BG);

  if (g_pcData.claude_progress > 0) {
    displayDrawProgressBar(20, 175, 200, 14, g_pcData.claude_progress, COLOR_CLAUDE);
    char progStr[24];
    sprintf(progStr, "%d%%", g_pcData.claude_progress);
    displayPrintCentered(progStr, 195, 1, COLOR_CLAUDE_LIGHT, COLOR_BG);
  }

  displayDrawFastHLine(0, 230, SCREEN_W, COLOR_DARK);

  strncpy(lastState, g_pcData.claude_state, sizeof(lastState));
  lastProgress = g_pcData.claude_progress;
}

void updateClaudeAnimation() {
  unsigned long now = millis();
  if (!isBlinking && now - lastBlink > 3000 + random(2000)) {
    isBlinking = true;
    lastBlink = now;

    // 眨眼 - 清除眼睛区域并重绘
    int sx = 120 - 40, sy = 70 - 40;
    displayFillRect(sx + 4 * 5, sy + 5 * 5, 2 * 5, 2 * 5, COLOR_CLAUDE);
    displayFillRect(sx + 10 * 5, sy + 5 * 5, 2 * 5, 2 * 5, COLOR_CLAUDE);
    displayDrawFastHLine(sx + 4 * 5, sy + 5 * 5 + 7, 2 * 5, COLOR_BLACK);
    displayDrawFastHLine(sx + 10 * 5, sy + 5 * 5 + 7, 2 * 5, COLOR_BLACK);
  }
  if (isBlinking && now - lastBlink > 150) {
    isBlinking = false;

    // 恢复眼睛
    int sx = 120 - 40, sy = 70 - 40;
    displayFillRect(sx + 4 * 5, sy + 5 * 5, 2 * 5, 2 * 5, COLOR_BLACK);
    displayFillRect(sx + 10 * 5, sy + 5 * 5, 2 * 5, 2 * 5, COLOR_BLACK);
  }
}

#endif
