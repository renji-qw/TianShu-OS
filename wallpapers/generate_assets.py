#!/usr/bin/env python3
"""天枢恒 OS 视觉资源生成（开发期运行，产物入库；不依赖镜像内字体）。

生成：
  wallpapers/tianshu-dawn.svg               静态紫罗兰晨光壁纸源文件（1920×1080）
  wallpapers/png/tianshu-dawn-1920x1080.png（及 3840×2160）
  wallpapers/png/tianshu-login-blur-1920x1080.png  SDDM 毛玻璃背景（预模糊，低内存可退回纯色）
  grub/theme/background.png                 1024×768 GRUB 主题背景（紫罗兰底 + 天枢恒 logo + 简化小标）
  grub/theme/select_*.png                   GRUB 选中条九宫格（#5A2E7A）
  grub/isolinux-splash-640x480.png          isolinux 菜单背景
  plymouth/themes/tianshu/*                 三段开机动画资源（线绽放→三字聚拢→静置淡入）
  plymouth/themes/tianshu-reduced/*         低内存/reduce-motion 精简版（仅天枢恒淡入）
  sddm/assets/*                             SDDM 头像框/角标
授权：图形与 Logo 派生自紫枢联合组织原稿，© 紫枢联合组织（详见 logo/LICENSE-NOTICE.md）
"""
import glob
import math
import os
import shutil
from pathlib import Path

import cairosvg
from PIL import Image, ImageDraw, ImageFilter

ROOT = Path(__file__).resolve().parent.parent

V1 = (226, 208, 232)   # #E2D0E8
V2 = (216, 209, 230)   # #D8D1E6
V3 = (206, 197, 219)   # #CEC5DB
CREAM = (245, 239, 230)  # #F5EFE6
DEEP = (90, 46, 122)     # #5A2E7A
CHARCOAL = (44, 44, 44)  # #2C2C2C
SAGE = (167, 191, 160)   # #A7BFA0
MUSTARD = (212, 175, 55)  # #D4AF37
NAVY = (31, 42, 92)      # #1F2A5C


def hexs(c):
    return "#%02X%02X%02X" % c


def radial_svg(size=1920, height=1080, for_grub=False):
    """静态紫罗兰“紫丁香晨光”构图：渐变底、柔和晨光、克制弧线、留白、原版转曲 logo 水印。"""
    logo_path = (ROOT / "logo/tianshu-heng-transparent-light.svg").read_text(encoding="utf-8")
    d = logo_path.split('d="', 1)[1].rsplit('"', 1)[0]
    w, h = size, height
    # 大图比例适配 1920 宽：logo 放右下留白处，低透明度作水印
    lw = 780 if w >= 1920 else 560
    lx = w - lw - int(w * 0.075)
    ly = int(h * 0.70)
    sc = lw / 2048.0
    if for_grub:
        # GRUB 主题：上方居中大 logo（清晰可见）+ 左上简化标另由 PNG 合成
        lw = int(w * 0.62)
        sc = lw / 2048.0
        lx = (w - lw) // 2
        ly = int(h * 0.14)
        op = 0.84
    else:
        op = 0.20
    return f'''<?xml version="1.0" encoding="UTF-8"?>
<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="{h}" viewBox="0 0 {w} {h}">
  <defs>
    <linearGradient id="dawn" x1="0" y1="0" x2="0.25" y2="1">
      <stop offset="0" stop-color="{hexs(V1)}"/>
      <stop offset="0.52" stop-color="{hexs(V2)}"/>
      <stop offset="1" stop-color="{hexs(V3)}"/>
    </linearGradient>
    <radialGradient id="lilac" cx="66%" cy="26%" r="62%">
      <stop offset="0" stop-color="{hexs(CREAM)}" stop-opacity="0.72"/>
      <stop offset="0.45" stop-color="{hexs(V1)}" stop-opacity="0.40"/>
      <stop offset="1" stop-color="{hexs(V2)}" stop-opacity="0"/>
    </radialGradient>
    <radialGradient id="sage" cx="12%" cy="92%" r="38%">
      <stop offset="0" stop-color="{hexs(SAGE)}" stop-opacity="0.18"/>
      <stop offset="1" stop-color="{hexs(SAGE)}" stop-opacity="0"/>
    </radialGradient>
    <linearGradient id="arc" x1="0" y1="0" x2="1" y2="0">
      <stop offset="0" stop-color="{hexs(DEEP)}" stop-opacity="0"/>
      <stop offset="0.5" stop-color="{hexs(DEEP)}" stop-opacity="0.20"/>
      <stop offset="1" stop-color="{hexs(DEEP)}" stop-opacity="0"/>
    </linearGradient>
  </defs>
  <rect width="{w}" height="{h}" fill="url(#dawn)"/>
  <rect width="{w}" height="{h}" fill="url(#lilac)"/>
  <rect width="{w}" height="{h}" fill="url(#sage)"/>
  <g fill="none" stroke="url(#arc)" stroke-width="1.6">
    <path d="M {-w*0.05:.0f} {h*0.68:.0f} C {w*0.28:.0f} {h*0.40:.0f}, {w*0.62:.0f} {h*0.36:.0f}, {w*1.05:.0f} {h*0.60:.0f}"/>
    <path d="M {-w*0.05:.0f} {h*0.78:.0f} C {w*0.30:.0f} {h*0.52:.0f}, {w*0.66:.0f} {h*0.48:.0f}, {w*1.05:.0f} {h*0.72:.0f}"/>
    <path d="M {-w*0.05:.0f} {h*0.88:.0f} C {w*0.32:.0f} {h*0.64:.0f}, {w*0.68:.0f} {h*0.60:.0f}, {w*1.05:.0f} {h*0.84:.0f}"/>
  </g>
  <circle cx="{w*0.76:.0f}" cy="{h*0.25:.0f}" r="{h*0.045:.0f}" fill="{hexs(MUSTARD)}" opacity="0.16"/>
  <g transform="translate({lx} {ly}) scale({sc:.6f})" opacity="{op}">
    <path fill="{hexs(DEEP if for_grub else CREAM)}" d="{d}"/>
  </g>
</svg>
'''


def gradient_bg(size, top=V2, mid=V1, bottom=V3):
    w, h = size
    img = Image.new("RGB", (1, h))
    px = img.load()
    for y in range(h):
        t = y / max(h - 1, 1)
        if t < 0.5:
            u = t / 0.5
            c = tuple(int(top[i] + (mid[i] - top[i]) * u) for i in range(3))
        else:
            u = (t - 0.5) / 0.5
            c = tuple(int(mid[i] + (bottom[i] - mid[i]) * u) for i in range(3))
        px[0, y] = c
    return img.resize((w, h), Image.BICUBIC).convert("RGBA")


def paste_center_alpha(canvas, fg, xy):
    canvas.alpha_composite(fg, xy)


def build_wallpapers():
    (ROOT / "wallpapers/png").mkdir(parents=True, exist_ok=True)
    svg = radial_svg(1920, 1080)
    (ROOT / "wallpapers/tianshu-dawn.svg").write_text(svg, encoding="utf-8")
    cairosvg.svg2png(bytestring=svg.encode(), write_to=str(ROOT / "wallpapers/png/tianshu-dawn-1920x1080.png"))
    svg4k = radial_svg(3840, 2160)
    cairosvg.svg2png(bytestring=svg4k.encode(), write_to=str(ROOT / "wallpapers/png/tianshu-dawn-3840x2160.png"))
    # SDDM 毛玻璃背景：预模糊，运行时不需要图形特效模块
    im = Image.open(ROOT / "wallpapers/png/tianshu-dawn-1920x1080.png").convert("RGB")
    blurred = im.filter(ImageFilter.GaussianBlur(radius=22))
    # 轻微提亮与低饱和，保证登录卡片对比度
    overlay = Image.new("RGB", blurred.size, (245, 239, 230))
    blurred = Image.blend(blurred, overlay, 0.14).filter(ImageFilter.GaussianBlur(radius=10))
    blurred.save(ROOT / "wallpapers/png/tianshu-login-blur-1920x1080.png", optimize=True)
    # 低内存/老硬件降级：纯三阶紫罗兰主色，无渐变/光晕计算
    Image.new("RGB", (1920, 1080), V1).save(ROOT / "wallpapers/png/tianshu-solid-violet-1920x1080.png", optimize=True)


def build_grub():
    theme = ROOT / "grub/theme"
    theme.mkdir(parents=True, exist_ok=True)
    size = (1024, 768)
    base_svg = radial_svg(1024, 768, for_grub=True)
    from io import BytesIO
    bg = Image.open(BytesIO(cairosvg.svg2png(bytestring=base_svg.encode()))).convert("RGBA")
    # 左上简化标 64×64（单色深紫，按 GRUB 64×64 图标规格导出）
    mark = Image.open(ROOT / "logo/png/tianshu-heng-mark-mono-64.png").convert("RGBA")
    bg.alpha_composite(mark, (44, 38))
    # 菜单区深紫留白面板（承托 #E2D0E8 浅紫白常规项 / #5A2E7A 选中条白字，保证不糊字）
    panel = Image.new("RGBA", bg.size, (0, 0, 0, 0))
    pd = ImageDraw.Draw(panel)
    pd.rounded_rectangle([72, 330, 952, 728], radius=18, fill=(58, 44, 74, 228))
    pd.rounded_rectangle([72, 330, 952, 728], radius=18, outline=CREAM + (60,), width=1)
    bg.alpha_composite(panel)
    d = ImageDraw.Draw(bg)
    d.rounded_rectangle([44, 734, 60, 750], radius=8, fill=SAGE + (210,))
    d.line([(44, 760), (980, 760)], fill=DEEP + (38,), width=1)
    bg.convert("RGB").save(theme / "background.png", optimize=True)

    # 选中条九宫格：深紫 #5A2E7A
    names = ["c", "n", "s", "e", "w", "nw", "ne", "sw", "se"]
    for n in names:
        if n in ("nw", "ne", "sw", "se"):
            im = Image.new("RGBA", (12, 12), (0, 0, 0, 0))
            dr = ImageDraw.Draw(im)
            if n == "nw":
                dr.rounded_rectangle([0, 0, 23, 23], radius=12, fill=DEEP + (235,))
            elif n == "ne":
                dr.rounded_rectangle([-11, 0, 12, 23], radius=12, fill=DEEP + (235,))
            elif n == "sw":
                dr.rounded_rectangle([0, -11, 23, 12], radius=12, fill=DEEP + (235,))
            else:
                dr.rounded_rectangle([-11, -11, 12, 12], radius=12, fill=DEEP + (235,))
            im.save(theme / f"select_{n}.png")
        else:
            im = Image.new("RGBA", (12, 12), DEEP + (235,))
            im.save(theme / f"select_{n}.png")

    theme_txt = """# 天枢恒 OS — GRUB 主题（紫罗兰静态，克制；字体用 GRUB 自带 Unifont，避免方块字）
title-text: "TIANSHU HENG OS"
title-font: "Unifont Regular 16"
title-color: "#2C2C2C"
desktop-image: "background.png"
desktop-color: "#D8D1E6"
terminal-font: "Unifont Regular 16"
message-font: "Unifont Regular 16"
message-color: "#2C2C2C"

# 顶部标题（浅色留白处）
+ label {
  left = 118
  top = 46
  width = 860
  height = 30
  align = "left"
  text = "Serene · Resilient · Essential"
  font = "Unifont Regular 16"
  color = "#5A2E7A"
}

# 启动项：浅紫白 #E2D0E8，选中深紫 #5A2E7A 底 + 白字
+ boot_menu {
  left = 15%
  top = 43%
  width = 70%
  height = 42%
  item_font = "Unifont Regular 16"
  item_color = "#E2D0E8"
  selected_item_font = "Unifont Regular 16"
  selected_item_color = "#F5EFE6"
  selected_item_pixmap_style = "select_*.png"
  item_height = 34
  item_padding = 8
  item_spacing = 6
  icon_width = 0
  icon_height = 0
  item_icon_space = 0
}

+ progress_bar {
  id = "__timeout__"
  left = 15%
  top = 88%
  width = 70%
  height = 10
  font = "Unifont Regular 16"
  text_color = "#5A2E7A"
  fg_color = "#5A2E7A"
  bg_color = "#E2D0E8"
  border_color = "#CEC5DB"
  text = "Booting in %d seconds..."
}
"""
    (theme / "theme.txt").write_text(theme_txt, encoding="utf-8")

    # isolinux 640×480 背景
    base = gradient_bg((640, 480), V1, V2, V3)
    # 柔和晨光
    glow = Image.new("RGBA", (640, 480), (0, 0, 0, 0))
    gd = ImageDraw.Draw(glow)
    for r in range(260, 0, -10):
        a = int(26 * (1 - r / 260))
        gd.ellipse([440 - r, 90 - r, 440 + r, 90 + r], fill=CREAM + (a,))
    base.alpha_composite(glow.filter(ImageFilter.GaussianBlur(12)))
    logo = Image.open(ROOT / "logo/png/tianshu-heng-transparent-light-512.png").convert("RGBA")
    # 浅色文字在浅紫底对比不足：使用深紫透明版作为主视觉，加淡奶油描边感
    logo_dark = Image.open(ROOT / "logo/png/tianshu-heng-transparent-dark-512.png").convert("RGBA")
    lw = 380
    logo_dark = logo_dark.resize((lw, int(logo_dark.height * lw / logo_dark.width)), Image.LANCZOS)
    base.alpha_composite(logo_dark, ((640 - lw) // 2, 26))
    mk = Image.open(ROOT / "logo/png/tianshu-heng-mark-mono-64.png").convert("RGBA")
    base.alpha_composite(mk, (22, 20))
    # 菜单区深紫面板（承托 #E2D0E8 常规项与 #5A2E7A 选中条，低对比不糊字）
    panel = Image.new("RGBA", base.size, (0, 0, 0, 0))
    pd = ImageDraw.Draw(panel)
    pd.rectangle([0, 156, 640, 480], fill=(58, 44, 74, 226))
    pd.line([(0, 156), (640, 156)], fill=CREAM + (54,), width=1)
    base.alpha_composite(panel)
    dr = ImageDraw.Draw(base)
    dr.rounded_rectangle([604, 444, 618, 458], radius=7, fill=SAGE + (220,))
    base.convert("RGB").save(ROOT / "grub/isolinux-splash-640x480.png", optimize=True)


def _crop_glyphs():
    """从转曲透明浅色 1024 图切出 天/枢/恒 三字（不含小字与副标）。"""
    src = Image.open(ROOT / "logo/png/tianshu-heng-transparent-dark-1024.png").convert("RGBA")
    W, H = src.size
    # 透明深紫版: 左右 4 字小标在顶部, 右侧推文在 x>~720; 主字占 x 0..~715, y 45..H
    boxes = {
        "tian": (0, int(H * 0.13), int(W * 0.225), H),
        "shu": (int(W * 0.228), int(H * 0.13), int(W * 0.472), H),
        "heng": (int(W * 0.486), int(H * 0.13), int(W * 0.70), H),
    }
    out = {}
    for k, box in boxes.items():
        im = src.crop(box)
        bbox = im.getbbox()
        if bbox:
            im = im.crop(bbox)
        out[k] = im
    return out


def build_plymouth():
    full = ROOT / "plymouth/themes/tianshu"
    red = ROOT / "plymouth/themes/tianshu-reduced"
    full.mkdir(parents=True, exist_ok=True)
    red.mkdir(parents=True, exist_ok=True)

    # ---- 三段动画素材 ----
    # 1) 细线绽放：48 帧 420×6 透明条（stroke-dashoffset 等价：逐帧增加绘制长度）
    line_dir = full / "line"
    line_dir.mkdir(exist_ok=True)
    for i in range(48):
        im = Image.new("RGBA", (420, 8), (0, 0, 0, 0))
        dr = ImageDraw.Draw(im)
        w = max(2, int(420 * (i + 1) / 48.0))
        x0 = (420 - w) // 2
        # 深紫细线 + 奶油高光，克制
        dr.line([(x0, 4), (x0 + w, 4)], fill=DEEP + (210,), width=2)
        dr.line([(x0, 3), (x0 + w, 3)], fill=CREAM + (170,), width=1)
        # 线端微光点（非粒子）
        dr.ellipse([x0 - 2, 1, x0 + 2, 5], fill=MUSTARD + (200,))
        dr.ellipse([x0 + w - 2, 1, x0 + w + 2, 5], fill=MUSTARD + (200,))
        im.save(line_dir / f"line_{i:02d}.png", optimize=True)
    # 2) 三字（天/枢/恒）深紫 #5A2E7A，来自转曲原稿（浅紫底上保证对比）
    glyphs = _crop_glyphs()
    for k, im in glyphs.items():
        im.save(full / f"glyph_{k}.png", optimize=True)
    # 3) 完成态：简化单色标（深紫 #5A2E7A）用于静置/低内存精简主题
    mark = Image.open(ROOT / "logo/png/tianshu-heng-mark-mono-256.png").convert("RGBA")
    mark.save(full / "mark.png", optimize=True)
    # 副标一行（烘焙位图，无字体依赖）：从透明深紫 logo 右侧推文裁剪
    src = Image.open(ROOT / "logo/png/tianshu-heng-transparent-dark-1024.png").convert("RGBA")
    W, H = src.size
    tag = src.crop((int(W * 0.70), int(H * 0.36), W, H))
    bbox = tag.getbbox()
    if bbox:
        tag = tag.crop(bbox)
    tag.save(full / "tagline.png", optimize=True)

    (full / "tianshu.plymouth").write_text("""[Plymouth Theme]
Name=天枢恒
Description=天枢恒 OS 开机动画：紫丁香细线绽放 → 聚成天枢恒三字 → 淡入静置（script 主题）
ModuleName=script

[script]
ImageDir=/usr/share/plymouth/themes/tianshu
ScriptFile=/usr/share/plymouth/themes/tianshu/tianshu.script
""", encoding="utf-8")

    (full / "tianshu.script").write_text("""# 天枢恒 OS — Plymouth script 主题（三段，约 3s；纯 PNG 精灵，无字体依赖）
# 0.0-1.0s  紫丁香细线自中心绽放（逐帧 stroke 生长，等价 stroke-dashoffset）
# 1.0-2.0s  细线收束，天/枢/恒三字依次聚拢淡入（30ms 级错峰）
# 2.0-3.0s  副标淡入后静置；密码/错误提示保留纯文本；退出平滑降透明度
# 低内存/老硬件/reduce-motion → 由 init-top 选择 tianshu-reduced（仅天枢恒淡入）

global.frame = 0;
global.progress = 0.0;
global.password = 0;
global.done = 0;

global.bg_top = [0.886, 0.816, 0.910];
global.bg_bot = [0.808, 0.773, 0.859];

global.line_img = [];
for (i = 0; i < 48; i++)
  {
    name = sprintf("line/line_%02d.png", i);
    global.line_img[i] = Image(name);
  }

global.glyph_tian = Image("glyph_tian.png");
global.glyph_shu = Image("glyph_shu.png");
global.glyph_heng = Image("glyph_heng.png");
global.mark = Image("mark.png");
global.tagline = Image("tagline.png");

global.sp_line = Sprite(global.line_img[0]);
global.sp_tian = Sprite(global.glyph_tian);
global.sp_shu = Sprite(global.glyph_shu);
global.sp_heng = Sprite(global.glyph_heng);
global.sp_mark = Sprite(global.mark);
global.sp_tag = Sprite(global.tagline);

for (i = 0; i < 5; i++)
  {
    global.sp_mark.SetOpacity(0);
    global.sp_tag.SetOpacity(0);
  }
global.sp_line.SetOpacity(0);
global.sp_tian.SetOpacity(0);
global.sp_shu.SetOpacity(0);
global.sp_heng.SetOpacity(0);
global.sp_mark.SetOpacity(0);
global.sp_tag.SetOpacity(0);

Window.SetBackgroundTopColor(global.bg_top[0], global.bg_top[1], global.bg_top[2]);
Window.SetBackgroundBottomColor(global.bg_bot[0], global.bg_bot[1], global.bg_bot[2]);

fun clamp01(v)
  {
    if (v < 0) return 0;
    if (v > 1) return 1;
    return v;
  }

fun layout()
  {
    W = Window.GetWidth();
    H = Window.GetHeight();
    gw = global.glyph_tian.GetWidth();
    gh = global.glyph_tian.GetHeight();
    gap = 10;
    total = gw * 3 + gap * 2;
    x0 = (W - total) / 2;
    y0 = (H - gh) / 2 - 6;
    global.sp_tian.SetX(x0);
    global.sp_tian.SetY(y0);
    global.sp_shu.SetX(x0 + gw + gap);
    global.sp_shu.SetY(y0);
    global.sp_heng.SetX(x0 + 2 * (gw + gap));
    global.sp_heng.SetY(y0);

    global.sp_line.SetX((W - global.line_img[0].GetWidth()) / 2);
    global.sp_line.SetY(y0 + gh + 26);

    mw = global.mark.GetWidth();
    mh = global.mark.GetHeight();
    global.sp_mark.SetX((W - mw) / 2);
    global.sp_mark.SetY((H - mh) / 2);
    tw = global.tagline.GetWidth();
    global.sp_tag.SetX((W - tw) / 2);
    global.sp_tag.SetY(y0 + gh + 18);
  }

fun refresh_callback()
  {
    global.frame = global.frame + 1;
    t = global.frame / 50.0;   # 50Hz 刷新，约 3s 完成三段
    layout();

    # 1) 0.0-1.0s 线绽放
    if (t < 1.0)
      {
        idx = Math.Int(t * 48);
        if (idx > 47) idx = 47;
        global.sp_line.SetImage(global.line_img[idx]);
        global.sp_line.SetOpacity(clamp01(t * 2.2));
        global.sp_tian.SetOpacity(0);
        global.sp_shu.SetOpacity(0);
        global.sp_heng.SetOpacity(0);
        global.sp_tag.SetOpacity(0);
        global.sp_mark.SetOpacity(0);
      }
    # 2) 1.0-2.0s 三字聚拢
    else if (t < 2.0)
      {
        u = t - 1.0;
        global.sp_line.SetOpacity(clamp01(1.0 - u * 2.4) * 0.85);
        global.sp_tian.SetOpacity(clamp01(u / 0.28));
        global.sp_shu.SetOpacity(clamp01((u - 0.12) / 0.28));
        global.sp_heng.SetOpacity(clamp01((u - 0.24) / 0.28));
        global.sp_tag.SetOpacity(0);
        global.sp_mark.SetOpacity(0);
      }
    # 3) 2.0-3.0s 副标淡入 + 静置
    else
      {
        u = t - 2.0;
        global.sp_line.SetOpacity(0);
        global.sp_tian.SetOpacity(clamp01(1.0 - u * 0.35));
        global.sp_shu.SetOpacity(clamp01(1.0 - u * 0.35));
        global.sp_heng.SetOpacity(clamp01(1.0 - u * 0.35));
        global.sp_tag.SetOpacity(clamp01(u / 0.6));
        global.sp_mark.SetOpacity(clamp01(u / 0.8) * 0.0);
      }

    if (global.password == 1)
      {
        global.sp_line.SetOpacity(0);
        global.sp_tian.SetOpacity(global.sp_tian.GetOpacity() * 0.5);
        global.sp_shu.SetOpacity(global.sp_shu.GetOpacity() * 0.5);
        global.sp_heng.SetOpacity(global.sp_heng.GetOpacity() * 0.5);
        global.sp_tag.SetOpacity(global.sp_tag.GetOpacity() * 0.5);
      }
  }

Plymouth.SetRefreshFunction(refresh_callback);

fun boot_progress_callback(duration, progress)
  {
    global.progress = progress;
    if (progress >= 1.0)
      {
        global.done = 1;
      }
  }
Plymouth.SetBootProgressFunction(boot_progress_callback);

fun display_normal_callback()
  {
    global.password = 0;
  }
Plymouth.SetDisplayNormalFunction(display_normal_callback);

fun display_password_callback(prompt, bullets)
  {
    global.password = 1;
  }
Plymouth.SetDisplayPasswordFunction(display_password_callback);

fun quit_callback()
  {
    global.sp_line.SetOpacity(0);
    global.sp_tian.SetOpacity(0);
    global.sp_shu.SetOpacity(0);
    global.sp_heng.SetOpacity(0);
    global.sp_tag.SetOpacity(0);
    global.sp_mark.SetOpacity(0);
  }
Plymouth.SetQuitFunction(quit_callback);
""", encoding="utf-8")

    # 精简主题（低内存/老硬件/reduce-motion）：仅天枢恒 mark 淡入
    shutil.copy(ROOT / "logo/png/tianshu-heng-mark-mono-256.png", red / "mark.png")
    (red / "tianshu-reduced.plymouth").write_text("""[Plymouth Theme]
Name=天枢恒（精简）
Description=低内存/老硬件/reduce-motion：跳过三段，仅天枢恒淡入
ModuleName=script

[script]
ImageDir=/usr/share/plymouth/themes/tianshu-reduced
ScriptFile=/usr/share/plymouth/themes/tianshu-reduced/tianshu-reduced.script
""", encoding="utf-8")
    (red / "tianshu-reduced.script").write_text("""# 天枢恒 OS — Plymouth 精简主题
# 触发：init-top/tianshu-motion 检测 MemTotal < 1.5GiB 或 cmdline tianshu.reduce_motion=1
# 行为：跳过线绽放/三字聚拢循环，仅保留约 300ms 柔化淡入并静置（淡入保留）

global.frame = 0;
global.password = 0;

global.mark = Image("mark.png");
global.sp = Sprite(global.mark);
global.sp.SetOpacity(0);

Window.SetBackgroundTopColor(0.886, 0.816, 0.910);
Window.SetBackgroundBottomColor(0.808, 0.773, 0.859);

fun refresh_callback()
  {
    global.frame = global.frame + 1;
    W = Window.GetWidth();
    H = Window.GetHeight();
    global.sp.SetX((W - global.mark.GetWidth()) / 2);
    global.sp.SetY((H - global.mark.GetHeight()) / 2);
    op = global.frame / 15.0;
    if (op > 1.0) op = 1.0;
    if (global.password == 1) op = op * 0.55;
    global.sp.SetOpacity(op);
  }
Plymouth.SetRefreshFunction(refresh_callback);

fun display_normal_callback() { global.password = 0; }
Plymouth.SetDisplayNormalFunction(display_normal_callback);
fun display_password_callback(p, b) { global.password = 1; }
Plymouth.SetDisplayPasswordFunction(display_password_callback);
fun quit_callback() { global.sp.SetOpacity(0); }
Plymouth.SetQuitFunction(quit_callback);
""", encoding="utf-8")


def build_sddm_assets():
    adir = ROOT / "sddm/assets"
    adir.mkdir(parents=True, exist_ok=True)
    shutil.copy(ROOT / "logo/png/tianshu-heng-mark-mono-128.png", adir / "avatar-mark-128.png")
    shutil.copy(ROOT / "logo/png/tianshu-heng-transparent-dark-512.png", adir / "logo-dark-512.png")


def main():
    build_wallpapers()
    build_grub()
    build_plymouth()
    build_sddm_assets()
    print("visual assets generated")


if __name__ == "__main__":
    main()
