#include "serial_parser.h"

PCData g_pcData;

void initData() {
  memset(&g_pcData, 0, sizeof(PCData));
  strcpy(g_pcData.claude_state, "idle");
  strcpy(g_pcData.claude_task, "Waiting...");
  g_pcData.valid = false;
}

bool parsePCData(const char* jsonStr) {
  StaticJsonDocument<512> doc;
  if (deserializeJson(doc, jsonStr)) return false;

  // Claude 监视器数据
  if (doc.containsKey("claude")) {
    JsonObject claude = doc["claude"];
    if (claude.containsKey("state"))
      strncpy(g_pcData.claude_state, claude["state"], sizeof(g_pcData.claude_state));
    if (claude.containsKey("task"))
      strncpy(g_pcData.claude_task, claude["task"], sizeof(g_pcData.claude_task));
    if (claude.containsKey("progress"))
      g_pcData.claude_progress = claude["progress"];
  }

  // 性能数据
  if (doc.containsKey("perf")) {
    JsonObject perf = doc["perf"];
    if (perf.containsKey("cpu"))  g_pcData.cpu_usage = perf["cpu"];
    if (perf.containsKey("cpu_temp")) g_pcData.cpu_temp = perf["cpu_temp"];
    if (perf.containsKey("ram"))  g_pcData.ram_usage = perf["ram"];
    if (perf.containsKey("gpu"))  g_pcData.gpu_usage = perf["gpu"];
    if (perf.containsKey("gpu_temp")) g_pcData.gpu_temp = perf["gpu_temp"];
    if (perf.containsKey("gpu_name"))
      strncpy(g_pcData.gpu_name, perf["gpu_name"], sizeof(g_pcData.gpu_name));
  }

  // 天气数据
  if (doc.containsKey("weather")) {
    JsonObject w = doc["weather"];
    if (w.containsKey("code"))   g_pcData.weather_code = w["code"];
    if (w.containsKey("temp"))   g_pcData.weather_temp = w["temp"];
    if (w.containsKey("humi"))   g_pcData.weather_humidity = w["humi"];
    if (w.containsKey("wind"))   g_pcData.weather_wind = w["wind"];
    if (w.containsKey("city"))
      strncpy(g_pcData.weather_city, w["city"], sizeof(g_pcData.weather_city));
  }

  // 时间数据
  if (doc.containsKey("time")) {
    JsonObject t = doc["time"];
    if (t.containsKey("hour"))   g_pcData.hour = t["hour"];
    if (t.containsKey("min"))    g_pcData.minute = t["min"];
    if (t.containsKey("month"))  g_pcData.month = t["month"];
    if (t.containsKey("day"))    g_pcData.day = t["day"];
    if (t.containsKey("wday"))   g_pcData.weekday = t["wday"];
  }

  g_pcData.valid = true;
  return true;
}
