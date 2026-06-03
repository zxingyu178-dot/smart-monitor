#!/usr/bin/env python3
"""
生成 16x16 中文字体 C 数组
使用 Pillow 库渲染中文字符为位图
"""
from PIL import Image, ImageDraw, ImageFont
import os

# 需要的中文字符
CHARS = "监控性能天气时钟思考输入休眠空闲进度温度湿度风速启动等待连接你好世界正在运行系统"

def char_to_bitmap(char, font_path=None, size=16):
    """将单个字符渲染为 16x16 位图"""
    img = Image.new('1', (size, size), 0)  # 黑色背景
    draw = ImageDraw.Draw(img)

    # 尝试使用系统中文字体
    font = None
    font_paths = [
        "C:/Windows/Fonts/simhei.ttf",      # 黑体
        "C:/Windows/Fonts/msyh.ttc",         # 微软雅黑
        "C:/Windows/Fonts/simsun.ttc",       # 宋体
        "C:/Windows/Fonts/stzhongs.ttf",     # 华文中宋
    ]

    for fp in font_paths:
        if os.path.exists(fp):
            try:
                font = ImageFont.truetype(fp, size - 2)
                break
            except:
                continue

    if font is None:
        print("ERROR: No Chinese font found!")
        return None

    # 居中绘制
    bbox = draw.textbbox((0, 0), char, font=font)
    w = bbox[2] - bbox[0]
    h = bbox[3] - bbox[1]
    x = (size - w) // 2 - bbox[0]
    y = (size - h) // 2 - bbox[1]
    draw.text((x, y), char, fill=1, font=font)

    # 转为字节数组
    pixels = list(img.getdata())
    bitmap = []
    for row in range(size):
        byte1 = 0
        byte2 = 0
        for col in range(8):
            if pixels[row * size + col]:
                byte1 |= (0x80 >> col)
        for col in range(8, min(16, size)):
            if pixels[row * size + col]:
                byte2 |= (0x80 >> (col - 8))
        bitmap.append(byte1)
        bitmap.append(byte2)

    return bitmap

def main():
    output = []
    output.append('// Auto-generated Chinese font 16x16')
    output.append('// Format: {encoding_bytes, 32_bitmap_bytes}')
    output.append('')
    output.append('struct ChineseChar {')
    output.append('  uint8_t encoding[3];')
    output.append('  uint8_t bitmap[32];')
    output.append('};')
    output.append('')
    output.append('const ChineseChar chinese_font[] PROGMEM = {')

    count = 0
    for char in CHARS:
        bitmap = char_to_bitmap(char)
        if bitmap:
            # UTF-8 encoding (3 bytes for Chinese)
            encoded = char.encode('utf-8')
            hex_bytes = ', '.join(f'0x{b:02X}' for b in encoded)
            hex_bitmap = ', '.join(f'0x{b:02X}' for b in bitmap)
            output.append(f'  {{{{{hex_bytes}}}, {{{hex_bitmap}}}}},  // {char}')
            count += 1

    output.append('};')
    output.append(f'const int chinese_font_count = {count};')

    # 写入文件
    with open('d:/Smart_Monitor/src/chinese_font.h', 'w', encoding='utf-8') as f:
        f.write('\n'.join(output))

    print(f'Generated {count} characters -> src/chinese_font.h')

if __name__ == '__main__':
    main()
