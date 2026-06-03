"""
Smart Monitor - PC 端数据采集脚本
通过 USB Serial 向 ESP32-C3 发送 JSON 数据
"""

import json
import time
import serial
import serial.tools.list_ports
from system_stats import get_system_stats
from weather import get_weather

# 配置
SERIAL_BAUD = 115200
UPDATE_INTERVAL = 2  # 秒
WEATHER_INTERVAL = 300  # 天气更新间隔（秒）

def find_esp32_port():
    """自动查找 ESP32-C3 串口"""
    ports = serial.tools.list_ports.comports()
    for port in ports:
        if "ESP32" in port.description or "CP210" in port.description or "UART" in port.description:
            print(f"Found ESP32: {port.device}")
            return port.device
    # 列出所有端口供用户选择
    print("Available ports:")
    for i, port in enumerate(ports):
        print(f"  {i}: {port.device} - {port.description}")
    if ports:
        idx = input(f"Select port [0-{len(ports)-1}]: ").strip()
        try:
            return ports[int(idx)].device
        except (ValueError, IndexError):
            pass
    return None

def build_json(stats, weather_data, hour, minute, month, day, weekday):
    """构建发送给 ESP32 的 JSON"""
    data = {
        "claude": {
            "state": "typing",  # 可扩展为从 Claude API 获取
            "task": "Monitoring...",
            "progress": 0
        },
        "perf": {
            "cpu": round(stats["cpu_percent"], 1),
            "cpu_temp": round(stats.get("cpu_temp", 0), 1),
            "ram": round(stats["ram_percent"], 1),
            "gpu": round(stats.get("gpu_percent", 0), 1),
            "gpu_temp": round(stats.get("gpu_temp", 0), 1),
            "gpu_name": stats.get("gpu_name", "")
        },
        "weather": {
            "code": weather_data.get("code", 100),
            "temp": weather_data.get("temp", 0),
            "humi": weather_data.get("humidity", 0),
            "wind": weather_data.get("wind_speed", 0),
            "city": weather_data.get("city", "Unknown")
        },
        "time": {
            "hour": hour,
            "min": minute,
            "month": month,
            "day": day,
            "wday": weekday
        }
    }
    return data

def main():
    print("=== Smart Monitor ===")

    # 查找串口
    port = find_esp32_port()
    if not port:
        print("No ESP32 found! Plug in USB and try again.")
        return

    print(f"Connecting to {port}...")
    ser = serial.Serial(port, SERIAL_BAUD, timeout=1)
    time.sleep(2)  # 等待 ESP32 重启

    print("Connected! Sending data...")
    print("Press Ctrl+C to stop.\n")

    last_weather_time = 0
    weather_data = {}

    try:
        while True:
            now = time.time()
            local_time = time.localtime()

            # 获取系统状态
            stats = get_system_stats()

            # 更新天气（每5分钟）
            if now - last_weather_time > WEATHER_INTERVAL:
                try:
                    weather_data = get_weather()
                    last_weather_time = now
                except Exception as e:
                    print(f"Weather error: {e}")

            # 构建并发送 JSON
            data = build_json(
                stats, weather_data,
                local_time.tm_hour, local_time.tm_min,
                local_time.tm_mon, local_time.tm_mday,
                local_time.tm_wday
            )

            json_str = json.dumps(data) + "\n"
            ser.write(json_str.encode())

            # 打印状态
            cpu = stats["cpu_percent"]
            ram = stats["ram_percent"]
            temp_str = weather_data.get("temp", "?")
            city = weather_data.get("city", "?")
            print(f"\rCPU: {cpu:5.1f}%  RAM: {ram:5.1f}%  |  {city} {temp_str}C", end="", flush=True)

            time.sleep(UPDATE_INTERVAL)

    except KeyboardInterrupt:
        print("\n\nStopped.")
    finally:
        ser.close()

if __name__ == "__main__":
    main()
