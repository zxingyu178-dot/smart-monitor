#ifndef SERIAL_PARSER_H
#define SERIAL_PARSER_H

#include <ArduinoJson.h>

// 从 PC 接收的数据结构
struct PCData {
  // Claude 监视器
  char claude_state[32];    // "thinking", "typing", "idle", "sleeping"
  char claude_task[64];     // 当前任务描述
  int  claude_progress;     // 进度 0-100

  // 性能监视器
  float cpu_usage;
  float cpu_temp;
  float ram_usage;
  float gpu_usage;
  float gpu_temp;
  char  gpu_name[32];

  // 天气时钟
  int   weather_code;       // 和风天气代码
  float weather_temp;
  float weather_humidity;
  float weather_wind;
  char  weather_city[32];
  int   hour;
  int   minute;
  int   month;
  int   day;
  int   weekday;            // 0=周日

  // 通用
  bool  valid;
};

extern PCData g_pcData;

// 解析 JSON 字符串
bool parsePCData(const char* jsonStr);

// 初始化数据
void initData();

#endif
