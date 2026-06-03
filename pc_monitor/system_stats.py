"""
系统状态采集模块
获取 CPU、RAM、GPU 使用率和温度
"""

import psutil
import platform

def get_cpu_temp():
    """获取 CPU 温度"""
    try:
        temps = psutil.sensors_temperatures()
        if temps:
            for name, entries in temps.items():
                if entries:
                    return entries[0].current
    except Exception:
        pass
    return 0

def get_gpu_info():
    """获取 GPU 信息 (Windows: 通过 WMI 或 nvidia-smi)"""
    info = {"percent": 0, "temp": 0, "name": ""}

    # 尝试用 GPUtil
    try:
        import GPUtil
        gpus = GPUtil.getGPUs()
        if gpus:
            gpu = gpus[0]
            info["percent"] = gpu.load * 100
            info["temp"] = gpu.temperature
            info["name"] = gpu.name
            return info
    except ImportError:
        pass
    except Exception:
        pass

    # 备用: Windows 下尝试 nvidia-smi
    if platform.system() == "Windows":
        try:
            import subprocess
            result = subprocess.run(
                ["nvidia-smi", "--query-gpu=name,utilization.gpu,temperature.gpu",
                 "--format=csv,noheader,nounits"],
                capture_output=True, text=True, timeout=5
            )
            if result.returncode == 0:
                parts = result.stdout.strip().split(", ")
                if len(parts) >= 3:
                    info["name"] = parts[0]
                    info["percent"] = float(parts[1])
                    info["temp"] = float(parts[2])
                    return info
        except Exception:
            pass

    return info

def get_system_stats():
    """获取完整系统状态"""
    cpu_percent = psutil.cpu_percent(interval=0.1)
    ram = psutil.virtual_memory()

    gpu_info = get_gpu_info()

    return {
        "cpu_percent": cpu_percent,
        "cpu_temp": get_cpu_temp(),
        "ram_percent": ram.percent,
        "gpu_percent": gpu_info["percent"],
        "gpu_temp": gpu_info["temp"],
        "gpu_name": gpu_info["name"]
    }
