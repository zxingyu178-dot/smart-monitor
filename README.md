# Smart Monitor - ESP32 桌面摆件

实时显示 PC 性能、Claude AI 状态、天气和时间的桌面小摆件。

## 硬件要求

- ESP32-C3 开发板
- 240x240 ST7789 TFT 显示屏
- 按钮（用于切换页面）

## 引脚连接

| 屏幕引脚 | ESP32-C3 GPIO | 说明 |
|---------|---------------|------|
| SCLK    | 2             | SPI 时钟 |
| MOSI    | 3             | SPI 数据 |
| DC      | 4             | 数据/命令 |
| RST     | 5             | 复位 |
| BL      | 6             | 背光 |
| VCC     | 3.3V          | 电源 |
| GND     | GND           | 地 |

按钮：GPIO 9

## 功能页面

1. **Claude Monitor** - 显示 Claude AI 状态（思考/打字/空闲/睡眠）
2. **PC Monitor** - 显示 CPU、RAM、GPU 使用率
3. **Weather & Clock** - 显示天气、时间、日期

## 快速开始

### 1. 烧录固件

```bash
# 安装 PlatformIO（如果还没装）
pip install platformio

# 编译并烧录
cd Smart_Monitor
pio run -t upload
```

### 2. 安装 PC 端依赖

```bash
cd Smart_Monitor
pip install -r requirements.txt
```

### 3. 运行 PC 端脚本

```bash
# 自动检测串口
python pc_monitor.py

# 或指定串口（Windows）
python pc_monitor.py  # 会列出可用端口供选择

# 测试模式（发送模拟数据）
python pc_monitor.py test
```

## 文件结构

```
Smart_Monitor/
├── src/
│   ├── main.cpp           # 主程序
│   ├── display.h/.cpp     # 显示屏驱动
│   ├── serial_parser.h/.cpp # 串口数据解析
│   ├── ui_claude.h        # Claude 监视器页面
│   ├── ui_perf.h          # PC 性能页面
│   └── ui_weather.h       # 天气时钟页面
├── lib/
│   └── Arduino_ST7789/     # 屏幕驱动库（已优化）
├── pc_monitor.py          # PC 端数据采集脚本
├── requirements.txt       # Python 依赖
└── platformio.ini         # PlatformIO 配置
```

## 串口数据格式

ESP32 接收 JSON 格式数据：

```json
// 性能数据
{"perf": {"cpu": 45, "cpu_temp": 62, "ram": 68, "gpu": 30, "gpu_temp": 45, "gpu_name": "RTX 3060"}}

// Claude 状态
{"claude": {"state": "typing", "task": "Coding...", "progress": 75}}

// 天气数据
{"weather": {"code": 100, "temp": 25, "humi": 60, "wind": 3, "city": "Beijing"}}

// 时间数据
{"time": {"hour": 14, "min": 30, "month": 5, "day": 31, "wday": 6}}
```

## 自定义

### 修改引脚

编辑 `src/display.h`：

```cpp
#define TFT_SCLK  2
#define TFT_MOSI  3
#define TFT_DC    4
#define TFT_RST   5
#define TFT_BL    6
```

### 修改刷新频率

编辑 `src/main.cpp`：

```cpp
#define REFRESH_INTERVAL 500  // 毫秒
```

## 故障排除

### 屏幕不亮
- 检查接线是否正确
- 确认背光引脚（BL）已连接
- 检查电源是否正常

### 刷新很慢
- 确保使用的是优化后的 `Arduino_ST7789` 库
- 检查 SPI 引脚是否正确

### 串口连接失败
- 确认安装了 CH340/CP2102 驱动
- 关闭其他可能占用串口的程序
- 尝试手动选择串口号

## 许可证

MIT License
