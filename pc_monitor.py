"""
Smart Monitor PC 端数据采集脚本
通过串口向 ESP32 发送 CPU、RAM、GPU 使用率等数据
"""

import serial
import serial.tools.list_ports
import json
import time
import sys
import psutil
import platform

# 尝试导入 GPU 库
try:
    import GPUtil
    HAS_GPUTIL = True
except ImportError:
    HAS_GPUTIL = False
    print("[警告] 未安装 GPUtil，GPU 数据将不可用")
    print("       安装命令: pip install gputil")

# 配置
SERIAL_PORT = "COM11"  # ESP32 串口
SERIAL_BAUD = 115200
UPDATE_INTERVAL = 2  # 秒

class PCMonitor:
    def __init__(self):
        self.serial = None
        self.gpus = []
        if HAS_GPUTIL:
            try:
                self.gpus = GPUtil.getGPUs()
            except:
                pass

    def find_serial_port(self):
        """自动检测串口"""
        ports = serial.tools.list_ports.comports()
        for port in ports:
            # ESP32 常见的 USB VID
            if 'ESP32' in port.description or 'CH340' in port.description or 'CP210' in port.description:
                print(f"[检测到] {port.device} - {port.description}")
                return port.device
            # 列出所有端口供选择
        print("\n[可用串口]")
        for i, port in enumerate(ports):
            print(f"  {i}: {port.device} - {port.description}")
        if ports:
            idx = input("\n请选择端口编号: ").strip()
            if idx.isdigit() and 0 <= int(idx) < len(ports):
                return ports[int(idx)].device
        return None

    def connect(self, port=None):
        """连接串口"""
        if port is None:
            port = SERIAL_PORT or self.find_serial_port()
        if port is None:
            print("[错误] 未找到串口")
            return False

        try:
            self.serial = serial.Serial(port, SERIAL_BAUD, timeout=1)
            print(f"[已连接] {port} @ {SERIAL_BAUD}bps")
            time.sleep(2)  # 等待 ESP32 重启
            return True
        except Exception as e:
            print(f"[错误] 连接失败: {e}")
            return False

    def get_cpu_info(self):
        """获取 CPU 信息"""
        usage = psutil.cpu_percent(interval=0.1)
        # 尝试获取 CPU 温度（Windows 需要 OpenHardwareMonitor）
        temp = 0
        try:
            temps = psutil.sensors_temperatures()
            if temps:
                for name, entries in temps.items():
                    if entries:
                        temp = entries[0].current
                        break
        except:
            pass
        return usage, temp

    def get_ram_info(self):
        """获取内存信息"""
        mem = psutil.virtual_memory()
        return mem.percent

    def get_gpu_info(self):
        """获取 GPU 信息"""
        if not self.gpus:
            return 0, 0, "N/A"
        try:
            self.gpus = GPUtil.getGPUs()
            if self.gpus:
                gpu = self.gpus[0]
                return gpu.load * 100 if gpu.load else 0, \
                       gpu.temperature if gpu.temperature else 0, \
                       gpu.name
        except:
            pass
        return 0, 0, "N/A"

    def collect_data(self):
        """采集所有数据"""
        cpu_usage, cpu_temp = self.get_cpu_info()
        ram_usage = self.get_ram_info()
        gpu_usage, gpu_temp, gpu_name = self.get_gpu_info()

        data = {
            "perf": {
                "cpu": round(cpu_usage, 1),
                "cpu_temp": round(cpu_temp, 1),
                "ram": round(ram_usage, 1),
                "gpu": round(gpu_usage, 1),
                "gpu_temp": round(gpu_temp, 1),
                "gpu_name": gpu_name[:32] if gpu_name else "N/A"
            }
        }
        return data

    def send_data(self, data):
        """发送数据到 ESP32"""
        if not self.serial or not self.serial.is_open:
            return False
        try:
            json_str = json.dumps(data) + '\n'
            self.serial.write(json_str.encode('utf-8'))
            return True
        except Exception as e:
            print(f"[错误] 发送失败: {e}")
            return False

    def receive_data(self):
        """接收 ESP32 返回的数据"""
        if not self.serial or not self.serial.is_open:
            return None
        try:
            if self.serial.in_waiting:
                line = self.serial.readline().decode('utf-8', errors='ignore').strip()
                if line:
                    return line
        except:
            pass
        return None

    def run(self):
        """主循环"""
        if not self.connect():
            return

        print("\n[运行中] 按 Ctrl+C 停止\n")
        print(f"{'CPU':>6} {'RAM':>6} {'GPU':>6} {'Temp':>6}")
        print("-" * 30)

        try:
            while True:
                # 采集并发送数据
                data = self.collect_data()
                if self.send_data(data):
                    # 打印状态
                    p = data['perf']
                    print(f"\rCPU:{p['cpu']:5.1f}% RAM:{p['ram']:5.1f}% GPU:{p['gpu']:5.1f}% T:{p['cpu_temp']:.0f}C", end='')

                # 接收 ESP32 数据（如果有）
                recv = self.receive_data()
                if recv:
                    print(f"\n[收到] {recv}")

                time.sleep(UPDATE_INTERVAL)

        except KeyboardInterrupt:
            print("\n\n[停止]")
        finally:
            if self.serial:
                self.serial.close()


def test_mode():
    """测试模式 - 发送模拟数据"""
    print("[测试模式] 发送模拟数据\n")

    monitor = PCMonitor()
    if not monitor.connect():
        return

    test_data = [
        {"perf": {"cpu": 45, "cpu_temp": 62, "ram": 68, "gpu": 30, "gpu_temp": 45, "gpu_name": "RTX 3060"}},
        {"perf": {"cpu": 72, "cpu_temp": 71, "ram": 75, "gpu": 85, "gpu_temp": 68, "gpu_name": "RTX 3060"}},
        {"perf": {"cpu": 25, "cpu_temp": 48, "ram": 52, "gpu": 15, "gpu_temp": 38, "gpu_name": "RTX 3060"}},
        {"claude": {"state": "thinking", "task": "Analyzing code...", "progress": 30}},
        {"claude": {"state": "typing", "task": "Writing display...", "progress": 75}},
        {"claude": {"state": "idle", "task": "Waiting...", "progress": 0}},
        {"time": {"hour": 14, "min": 30, "month": 5, "day": 31, "wday": 6}},
        {"weather": {"code": 100, "temp": 25, "humi": 60, "wind": 3, "city": "Beijing"}},
    ]

    try:
        for i, data in enumerate(test_data):
            print(f"[发送 {i+1}/{len(test_data)}] {json.dumps(data)}")
            monitor.send_data(data)
            time.sleep(2)
        print("\n[完成] 测试数据已发送")
    except KeyboardInterrupt:
        print("\n[停止]")
    finally:
        if monitor.serial:
            monitor.serial.close()


if __name__ == "__main__":
    if len(sys.argv) > 1 and sys.argv[1] == "test":
        test_mode()
    else:
        monitor = PCMonitor()
        monitor.run()
