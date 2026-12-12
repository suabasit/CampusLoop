"""Draws the app icon and the sample pictures. Needs Pillow: pip install pillow"""
import math
import random
from pathlib import Path
from PIL import Image, ImageDraw, ImageFilter

ROOT = Path(__file__).resolve().parent.parent / "resources"
SIDE = 900
S = 2  # drawn at twice the size, then shrunk for smooth edges


def gradient(size, stops):
    strip = Image.new("RGB", (1, 256))
    for y in range(256):
        t = y / 255 * (len(stops) - 1)
        i = min(int(t), len(stops) - 2)
        strip.putpixel((0, y), tuple(round(a + (b - a) * (t - i)) for a, b in zip(stops[i], stops[i + 1])))
    return strip.resize(size, Image.BICUBIC)


def ridge(draw, base, waves, color, jag=0, seed=0):
    side = SIDE * S
    rng = random.Random(seed)
    points, offset = [(0, side)], 0
    for x in range(0, side + 8, 8):
        offset = max(-jag, min(jag, offset + rng.uniform(-jag, jag) * 0.25))
        y = base + sum(a * math.sin(x / side * f * math.tau + p) for a, f, p in waves)
        points.append((x, (y + offset) * side))
    draw.polygon(points + [(side, side)], fill=color)


def glow(image, center, radius, color, spread):
    side = SIDE * S
    mask = Image.new("L", image.size, 0)
    x, y, r = center[0] * side, center[1] * side, radius * side
    ImageDraw.Draw(mask).ellipse((x - r, y - r, x + r, y + r), fill=150)
    mask = mask.resize((225, 225)).filter(ImageFilter.GaussianBlur(spread)).resize(image.size, Image.BICUBIC)
    image.paste(Image.new("RGB", image.size, color), mask=mask)
    ImageDraw.Draw(image).ellipse((x - r * .6, y - r * .6, x + r * .6, y + r * .6), fill=color)


def stars(draw, count, below, seed):
    rng = random.Random(seed)
    for _ in range(count):
        x, y, r = rng.random() * SIDE * S, rng.random() * below * SIDE * S, rng.choice((1.5, 2, 3))
        draw.ellipse((x - r, y - r, x + r, y + r), fill=(235, 240, 255))


def pines(draw, base, color, count, height, seed):
    side, rng = SIDE * S, random.Random(seed)
    for i in range(count):
        x = (i + rng.uniform(-.3, .3)) / (count - 1) * side
        h = height * side * rng.uniform(.7, 1.2)
        foot = base * side
        for k in range(4):
            top, w = foot - h + k * h * .2, h * (.11 + .055 * k)
            draw.polygon([(x, top), (x - w, top + h * .34), (x + w, top + h * .34)], fill=color)
        draw.rectangle((x - h * .02, foot - h * .1, x + h * .02, foot + h * .1), fill=color)


def sunset():
    im = gradient((SIDE * S,) * 2, [(62, 42, 110), (214, 82, 108), (255, 170, 94), (255, 214, 140)])
    glow(im, (.62, .56), .11, (255, 240, 200), 22)
    d = ImageDraw.Draw(im)
    ridge(d, .70, [(.05, 1.2, .4), (.02, 3, 1)], (150, 62, 98), .02, 1)
    ridge(d, .79, [(.04, 1.6, 2), (.015, 4, 0)], (96, 40, 82), .015, 2)
    ridge(d, .89, [(.03, 1.1, 4)], (48, 24, 54))
    return im


def lake():
    im = gradient((SIDE * S,) * 2, [(96, 164, 220), (190, 222, 240), (246, 236, 220)])
    d = ImageDraw.Draw(im)
    ridge(d, .46, [(.10, 1.5, 0), (.04, 4, 1)], (126, 152, 184), .05, 3)
    ridge(d, .54, [(.06, 2.2, 2), (.03, 5, 0)], (74, 106, 140), .04, 4)
    half = SIDE * S * 3 // 5
    top = im.crop((0, half - (SIDE * S - half), SIDE * S, half)).transpose(Image.FLIP_TOP_BOTTOM)
    top = Image.blend(top, Image.new("RGB", top.size, (58, 110, 150)), .42).filter(ImageFilter.GaussianBlur(5))
    im.paste(top, (0, half))
    pines(ImageDraw.Draw(im), .615, (30, 58, 66), 26, .12, 5)
    return im


def city():
    im = gradient((SIDE * S,) * 2, [(12, 14, 40), (44, 34, 88), (150, 72, 120)])
    side, rng = SIDE * S, random.Random(8)
    d = ImageDraw.Draw(im)
    stars(d, 120, .45, 6)
    glow(im, (.76, .2), .07, (250, 244, 220), 12)
    d = ImageDraw.Draw(im)
    for color, low, high, lit in (((54, 40, 96), .3, .56, 0), ((22, 20, 48), .18, .46, .42)):
        x = 0
        while x < side:
            w = round(side * rng.uniform(.07, .13))
            top = round(side * (1 - rng.uniform(low, high)))
            d.rectangle((x, top, x + w, side), fill=color)
            step = 34
            for wx in range(x + 18, x + w - 26, step):
                for wy in range(top + 22, side, step + 8):
                    if rng.random() < lit:
                        d.rectangle((wx, wy, wx + 15, wy + 20), fill=rng.choice(((255, 214, 130), (255, 190, 100), (190, 214, 255))))
            x += w + rng.choice((0, 0, 12))
    return im


def forest():
    im = gradient((SIDE * S,) * 2, [(206, 230, 214), (160, 204, 182), (90, 150, 128)])
    glow(im, (.3, .25), .09, (255, 252, 224), 24)
    d = ImageDraw.Draw(im)
    for i, color in enumerate(((132, 178, 158), (84, 138, 118), (44, 96, 82), (18, 54, 50))):
        base = .56 + i * .14
        pines(d, base + .03, color, 20 - i * 4, .2 + i * .07, 20 + i)
        ridge(d, base, [(.02, 1.3, i)], color)
    return im


def beach():
    im = gradient((SIDE * S,) * 2, [(72, 176, 226), (166, 222, 240), (236, 246, 244)])
    glow(im, (.24, .2), .08, (255, 250, 214), 16)
    d = ImageDraw.Draw(im)
    for i, color in enumerate(((36, 140, 186), (62, 170, 200), (120, 208, 216), (236, 250, 248), (240, 214, 164), (228, 196, 140))):
        ridge(d, (.52, .62, .70, .77, .79, .91)[i], [(.012 if i else 0, 1.4, i), (.006 if i else 0, 3.2, i * 2)], color)
    side = SIDE * S
    d.polygon([(side * .70, side * .50), (side * .70, side * .30), (side * .80, side * .50)], fill=(255, 255, 255))
    d.polygon([(side * .69, side * .50), (side * .69, side * .34), (side * .62, side * .50)], fill=(250, 120, 100))
    d.polygon([(side * .60, side * .515), (side * .82, side * .515), (side * .78, side * .55), (side * .64, side * .55)], fill=(120, 62, 50))
    return im


def aurora():
    im = gradient((SIDE * S,) * 2, [(6, 12, 34), (14, 34, 66), (28, 72, 92)])
    stars(ImageDraw.Draw(im), 200, .7, 11)
    for color, base, phase in (((70, 240, 170), .34, 0), ((120, 120, 250), .24, 1.6), ((90, 230, 210), .44, 3)):
        mask = Image.new("L", (450, 450), 0)
        d = ImageDraw.Draw(mask)
        for x in range(450):
            foot = (base + .09 * math.sin(x / 450 * 1.4 * math.tau + phase) + .03 * math.sin(x / 450 * 4 * math.tau)) * 450
            tall = 120 + 45 * math.sin(x / 450 * 5 * math.tau + phase)
            for k in range(int(tall)):
                d.point((x, foot - k), fill=int(150 * (1 - k / tall) ** 1.6))
        mask = mask.filter(ImageFilter.GaussianBlur(4)).resize(im.size, Image.BICUBIC)
        im.paste(Image.new("RGB", im.size, color), mask=mask)
    d = ImageDraw.Draw(im)
    ridge(d, .76, [(.06, 1.3, 1), (.02, 4, 0)], (14, 32, 50), .04, 12)
    pines(d, .93, (5, 14, 24), 24, .16, 13)
    ridge(d, .90, [(.015, 1.5, 0)], (5, 14, 24))
    return im


def icon():
    n = 1024
    im = gradient((n, n), [(56, 189, 248), (59, 130, 246), (79, 70, 229)]).convert("RGBA")
    d = ImageDraw.Draw(im)
    c, radius, stroke = n / 2, n * .31, n * .095
    middle = radius - stroke / 2
    d.arc((c - radius, c - radius, c + radius, c + radius), -8, 278, fill="white", width=round(stroke))
    for angle, r in ((-8, stroke / 2), (278, stroke / 2), (-45, n * .076)):
        reach = middle * (1.08 if angle == -45 else 1)
        x, y = c + reach * math.cos(math.radians(angle)), c + reach * math.sin(math.radians(angle))
        d.ellipse((x - r, y - r, x + r, y + r), fill="white")
    mask = Image.new("L", (n, n), 0)
    ImageDraw.Draw(mask).rounded_rectangle((0, 0, n - 1, n - 1), n * .22, fill=255)
    im.putalpha(mask)
    return im


if __name__ == "__main__":
    (ROOT / "art").mkdir(parents=True, exist_ok=True)
    for scene in (sunset, lake, city, forest, beach, aurora):
        scene().resize((SIDE, SIDE), Image.LANCZOS).save(ROOT / "art" / f"{scene.__name__}.png", optimize=True)
    mark = icon()
    mark.resize((256, 256), Image.LANCZOS).save(ROOT / "icons" / "campusloop.png", optimize=True)
    mark.resize((256, 256), Image.LANCZOS).save(ROOT / "icons" / "campusloop.ico", sizes=[(s, s) for s in (16, 24, 32, 48, 64, 128, 256)])
