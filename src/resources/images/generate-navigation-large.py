#!/usr/bin/env python3
"""Render the navigation icons at 160 px into sprite sheets for the large navigation view.

The icons come from displayapp/fonts/navigation.ttf (U+E900..U+E929), in the same order as
navigation0.png / navigation1.png. LVGL images are limited to 2048 px, so 12 icons go into
each of the 4 files. Requires Pillow.
"""
import os
from PIL import Image, ImageDraw, ImageFont

here = os.path.dirname(os.path.abspath(__file__))
font = ImageFont.truetype(os.path.join(here, "../../displayapp/fonts/navigation.ttf"), 150)
cell = 160
perFile = 12
icons = [chr(0xE900 + i) for i in range(42)]

for n in range((len(icons) + perFile - 1) // perFile):
    chunk = icons[n * perFile:(n + 1) * perFile]
    sheet = Image.new("LA", (cell, cell * len(chunk)), (0, 0))
    draw = ImageDraw.Draw(sheet)
    for i, icon in enumerate(chunk):
        left, top, right, bottom = font.getbbox(icon)
        x = (cell - (right - left)) // 2 - left
        y = i * cell + (cell - (bottom - top)) // 2 - top
        draw.text((x, y), icon, font=font, fill=(255, 255))
    sheet.save(os.path.join(here, f"navigation_large{n}.png"))
