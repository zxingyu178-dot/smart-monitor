# Smart Monitor 项目信息

## 基本信息

| 项目 | 详情 |
|---|---|
| 项目名称 | Smart Monitor |
| 开发板 | ESP32-C3 DevKitM-1 |
| 开发框架 | Arduino (PlatformIO) |
| 项目状态 | 开发中 |

## 架构

```
PC (Python)              ESP32-C3 + ST7789
┌─────────────┐  USB Serial  ┌────────────────┐
│ 采集脚本     │ ──JSON──→   │ 解析 + 渲染     │
│ · CPU/RAM    │             │ Page 0: Claude  │
│ · GPU        │             │ Page 1: 性能     │
│ · 天气(API)  │             │ Page 2: 天气时钟  │
│ · 系统时间   │             │ 按键切换页面     │
└─────────────┘             └────────────────┘
```

## 硬件

| 组件 | 型号 | 接口 |
|---|---|---|
| 主控 | ESP32-C3 DevKitM-1 | USB-C |
| 屏幕 | ST7789 1.3寸 240x240 IPS | SPI |
| 按键 | 2个（切换/确认） | GPIO2, GPIO5 |

## 软件依赖

### ESP32 (PlatformIO)
| 库 | 用途 |
|---|---|
| TFT_eSPI | TFT 屏幕驱动 |
| ArduinoJson | JSON 解析 |
| OneButton | 按键处理 |

### PC 端 (Python)
| 库 | 用途 |
|---|---|
| pyserial | USB 串口通信 |
| psutil | 系统状态采集 |
| GPUtil | GPU 状态采集 |

## 三个页面

| 页面 | 内容 | 更新频率 |
|---|---|---|
| Claude Monitor | Claude 表情 + 状态 + 任务 | 2s |
| PC Monitor | CPU/RAM/GPU 仪表盘 + 温度 | 2s |
| Weather Clock | 大字时间 + 天气图标 + 温度 | 5s |

## 使用方法

### 1. 安装 Python 依赖
```bash
cd pc_monitor
pip install -r requirements.txt
```

### 2. 配置天气 API
编辑 `pc_monitor/weather.py`，填入和风天气 API Key:
- 注册: https://dev.qweather.com/
- 免费额度: 1000次/天

### 3. 烧录 ESP32
```bash
pio run -t upload
```

### 4. 运行 PC 端脚本
```bash
cd pc_monitor
python main.py
```

## 串口数据格式 (JSON)

```json
{
  "claude": {"state": "typing", "task": "Coding...", "progress": 50},
  "perf": {"cpu": 45.2, "cpu_temp": 65, "ram": 68.5, "gpu": 30, "gpu_temp": 45, "gpu_name": "RTX 3060"},
  "weather": {"code": 100, "temp": 25, "humi": 60, "wind": 3, "city": "Beijing"},
  "time": {"hour": 14, "min": 30, "month": 5, "day": 31, "wday": 5}
}
```

## 文件结构

```
Smart_Pot/
├── src/
│   ├── main.cpp            # ESP32 主程序
│   ├── display.h/cpp       # TFT 显示初始化 + 绘图工具
│   ├── serial_parser.h/cpp # JSON 数据解析
│   ├── ui_claude.h         # Claude 监视器页面
│   ├── ui_perf.h           # 性能监视器页面
│   └── ui_weather.h        # 天气时钟页面
├── pc_monitor/
│   ├── main.py             # 入口
│   ├── system_stats.py     # CPU/RAM/GPU 采集
│   ├── weather.py          # 和风天气 API
│   └── requirements.txt
├── docs/
│   ├── project-info.md     # 本文件
│   ├── CHANGELOG.md        # 项目日志
│   └── components/         # 元器件库
├── platformio.ini
└── README.md
```
