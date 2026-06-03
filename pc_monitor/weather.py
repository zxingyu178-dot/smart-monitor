"""
和风天气 API 模块
免费 API: https://dev.qweather.com/
"""

import json
import urllib.request
import urllib.parse

# ===== 配置 =====
# 在这里填入你的和风天气 API Key
# 注册地址: https://dev.qweather.com/
API_KEY = "YOUR_API_KEY"
CITY = "北京"  # 默认城市，可改为你的城市
API_URL = "https://devapi.qweather.com/v7/weather/now"

def get_weather(city=None):
    """
    获取当前天气
    返回: {"code": 100, "temp": 25, "humidity": 60, "wind_speed": 3, "city": "北京"}
    """
    if city is None:
        city = CITY

    # 先获取城市 ID
    city_id = _get_city_id(city)
    if not city_id:
        return {"code": 100, "temp": 0, "humidity": 0, "wind_speed": 0, "city": city}

    # 获取天气
    params = urllib.parse.urlencode({
        "location": city_id,
        "key": API_KEY
    })
    url = f"{API_URL}?{params}"

    try:
        req = urllib.request.Request(url)
        with urllib.request.urlopen(req, timeout=10) as resp:
            data = json.loads(resp.read().decode())

        if data.get("code") == "200":
            now = data["now"]
            return {
                "code": int(now["icon"]),  # 和风天气代码
                "temp": float(now["temp"]),
                "humidity": float(now["humidity"]),
                "wind_speed": float(now["windSpeed"]),
                "city": city
            }
    except Exception as e:
        print(f"Weather API error: {e}")

    return {"code": 100, "temp": 0, "humidity": 0, "wind_speed": 0, "city": city}

def _get_city_id(city):
    """获取城市 ID"""
    params = urllib.parse.urlencode({
        "location": city,
        "key": API_KEY
    })
    url = f"https://geoapi.qweather.com/v2/city/lookup?{params}"

    try:
        req = urllib.request.Request(url)
        with urllib.request.urlopen(req, timeout=10) as resp:
            data = json.loads(resp.read().decode())

        if data.get("code") == "200" and data.get("location"):
            return data["location"][0]["id"]
    except Exception:
        pass

    return None


# 离线模式 / 无 API Key 时的模拟数据
def get_weather_mock(city="北京"):
    """模拟天气数据（无网络时使用）"""
    import random
    codes = [100, 101, 102, 103, 300, 305]
    return {
        "code": random.choice(codes),
        "temp": round(random.uniform(15, 35), 1),
        "humidity": round(random.uniform(30, 90), 1),
        "wind_speed": round(random.uniform(0, 10), 1),
        "city": city
    }


if __name__ == "__main__":
    # 测试
    if API_KEY == "YOUR_API_KEY":
        print("No API key set, using mock data:")
        print(get_weather_mock())
    else:
        print(get_weather())
