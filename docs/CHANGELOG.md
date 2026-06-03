# Smart Monitor 项目日志

## 2025-05-31

### 新项目启动

- 确认硬件：ESP32-C3 + ST7789 1.3寸 TFT 彩屏
- 创建项目文档体系

### v0.1 框架搭建

- ESP32 端：
  - TFT_eSPI 显示驱动
  - USB CDC 串口接收（JSON 协议）
  - 三个 UI 页面框架：Claude 监视器、性能监视器、天气时钟
  - Claude 表情像素画（开心/思考/打字/睡觉）+ 眨眼动画
  - 按键切换页面
- PC 端：
  - 系统状态采集（CPU/RAM/GPU，支持 nvidia-smi）
  - 和风天气 API 集成
  - USB Serial JSON 通信协议
- 文档：项目信息、使用说明

### v0.2 显示驱动修复（重大调试）

**问题**：屏幕只有背光，不显示内容

**排查过程**：
1. TFT_eSPI 库在 ESP32-C3 上崩溃（Store access fault，`_spi_cmd` 指针指向地址 0x10 无效）
2. Arduino SPI 库在 ESP32-C3 上报错（"SPI Does not have default pins"）
3. 商家提供的 Arduino_ST7789 库可用（软件 SPI bit-bang，SPI_MODE2）
4. 软件 SPI + `digitalWrite()` 太慢（全屏刷新 ~5 秒）

**最终方案**：自写显示驱动，直接寄存器写入
- 用 `GPIO_OUT_W1TS/W1TC` 寄存器代替 `digitalWrite()`（快 10 倍）
- `IRAM_ATTR` 把 SPI 函数放到指令 RAM（避免 Flash 延迟）
- 展开 8 位消除循环开销
- 内置 5x7 字体、基本图形、进度条组件
- 无外部库依赖

**根因**：ESP32-C3 的 SPI 外设与 TFT_eSPI/Arduino SPI 库不兼容

### 待开发

- [ ] UI 页面适配新显示 API（ui_claude.h, ui_perf.h, ui_weather.h）
- [ ] USB CDC 串口通信调试
- [ ] PC 端 Python 脚本调试
- [ ] 按键切换页面
- [ ] 动态效果（呼吸灯、滑动切换）
