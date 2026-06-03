# ESP32-C3 开发板

## 基本信息

| 参数 | 规格 |
|---|---|
| 型号 | ESP32-C3 DevKitM-1 |
| 芯片 | ESP32-C3 |
| 尺寸 | 21mm × 51mm |
| CPU | RISC-V 单核 160MHz |
| Flash | 4MB (SPI) |
| WiFi | 2.4G 802.11 b/g/n（板载 PCB 天线） |
| 蓝牙 | BLE 5.0 |
| 工作电压 | 3.3V（USB 5V 供电） |

## 资源概览

| 资源 | 数量 |
|---|---|
| UART | 2 路（UART0 ~ UART1） |
| ADC | 2 路 12-bit，最高 100KSPS |
| SPI | 1 路低速，主模式 |
| I2C | 1 路 |
| PWM | 4 路 |
| GPIO | 15 路（可复用） |
| LED | 2 路 |
| 复位按键 | 1 路 |
| BOOT 按键 | 1 路 |
| USB 转 TTL | 1 路（支持自动下载） |

## 引脚定义

### 左侧引脚（从上到下）

| 引脚 | GPIO | 功能 |
|---|---|---|
| 01 | GND | 接地 |
| 02 | GPIO00 | ADC0, UART1_TX |
| 03 | GPIO01 | ADC1, UART1_RX |
| 04 | GPIO12 | GPIO，输入/输出/高阻 |
| 05 | GPIO18 | GPIO，输入/输出/高阻 |
| 06 | GPIO19 | GPIO，输入/输出/高阻 |
| 07 | GND | 接地 |
| 08 | GPIO08 | GPIO，输入/输出/高阻 |
| 09 | GPIO09 | GPIO，输入/输出/高阻 |
| 10 | GPIO10 | GPIO，输入/输出/高阻 |
| 11 | GPIO11 | GPIO，输入/输出/高阻 |
| 12 | GPIO02 | GPIO，输入/输出/高阻 |
| 13 | GPIO03 | GPIO，输入/输出/高阻 |
| 14 | GPIO04 | GPIO，输入/输出/高阻 |
| 15 | GPIO05 | GPIO，输入/输出/高阻 |
| 16 | GPIO06 | GPIO，输入/输出/高阻 |

### 右侧引脚（从上到下）

| 引脚 | GPIO | 功能 |
|---|---|---|
| 17 | GND | 接地 |
| 18 | 3.3V | 芯片电源 |
| 19 | GPIO02 | SPI_CLK, PWM02 |
| 20 | GPIO03 | SPI_MOSI, PWM03 |
| 21 | GPIO10 | SPI_MISO, PWM01 |
| 22 | GPIO06 | GPIO，输入/输出/高阻 |
| 23 | GPIO07 | SPI_CS |
| 24 | GPIO11 | GPIO，输入/输出/高阻 |
| 25 | GND | 接地 |
| 26 | 3.3V | 芯片电源 |
| 27 | GPIO05 | I2C_SCL |
| 28 | GPIO04 | I2C_SDA, ADC4 |
| 29 | GPIO08 | GPIO，输入/输出/高阻 |
| 30 | GPIO09 | BOOT |
| 31 | 5V | 电源（USB VBUS） |
| 32 | GND | 接地 |

### 特殊功能引脚

| 引脚 | 说明 |
|---|---|
| Pin18/31 | 5V 电源（与 USB VBUS 相连） |
| Pin13/26 | 3.3V 芯片电源 |
| Pin01/07/25/32 | GND |
| Pin12 | RESET（芯片复位） |
| Pin30 | BOOT（进入下载模式） |
| Pin15 | PWB（芯片 3.3V 供电控制，高电平有效） |

## 本项目中的引脚分配

| GPIO | 用途 | 外设 |
|---|---|---|
| GPIO00 | 土壤湿度 ADC | 电容式土壤传感器 |
| GPIO01 | 水位检测 | 开关式水位传感器 |
| GPIO02 | 下一页按键 | OneButton |
| GPIO03 | 水泵控制 | 继电器/MOS管 |
| GPIO04 | 电池电压 ADC | 分压电路 |
| GPIO05 | 确认按键 | OneButton |
| GPIO08 | I2C SCL（传感器） | SHT31 / BH1750 |
| GPIO10 | I2C SDA（传感器） | SHT31 / BH1750 |
| GPIO20 | I2C SDA（传感器备用） | — |
| GPIO21 | OLED SCL | SSD1306（软件I2C） |

## 开发注意事项

- USB CDC 串口：需设置 `-D ARDUINO_USB_MODE=1 -D ARDUINO_USB_CDC_ON_BOOT=1`
- ADC 衰减：使用 `ADC_11db` 可获得 0~3.3V 全量程
- WiFi 天线：板载 PCB 天线，避免金属遮挡
