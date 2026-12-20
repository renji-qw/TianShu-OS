#!/usr/bin/env python3
"""天枢恒 Logo 派生脚本（原稿不覆盖）。

输入：logo/tianshu-heng-original.svg（内嵌 WOFF2 字体的原稿）
输出：
  logo/tianshu-heng-outlined.svg             三字+副标全部转曲，移除 <style>/@font-face/<text>/<mask>
  logo/tianshu-heng-transparent-dark.svg     透明底调配版（深紫，供浅色背景）
  logo/tianshu-heng-transparent-light.svg    透明底调配版（奶油白，供紫罗兰背景）
  logo/tianshu-heng-mark-mono.svg            由原稿“天”字轮廓派生的单色简化标（GRUB 64×64 等）
  logo/tianshu-heng-mark-light.svg           同上，浅色版
  logo/png/*.png                             各尺寸导出
依赖：fonttools、brotli、cairosvg（均为构建/开发期工具，不进镜像）
授权：原稿与派生图 © 紫枢联合组织，详见 logo/LICENSE-NOTICE.md
"""
import base64
import os
import re
import sys

from fontTools.pens.svgPathPen import SVGPathPen
from fontTools.pens.transformPen import TransformPen
from fontTools.ttLib import TTFont

ROOT = os.path.dirname(os.path.abspath(__file__))
ORIG = os.path.join(ROOT, "tianshu-heng-original.svg")

# 品牌色（唯一来源）
VIOLET_DEEP = "#5A2E7A"
CREAM = "#F5EFE6"
MINT_BG = "#b6d6c2"
BLOCK_BG = "#fffedb"
BIG_COLORS = ["#d9e0ff", "#e4e3ff", "#d9dbff"]

# 原稿坐标（逐项对应 tianshu-heng-original.svg）
SMALL_TEXT = ("紫枢联合", 0.0, 0.0, 102.40, "rgba(255, 255, 255, 0.89)", "hanging", "start")
BIG_TEXTS = [
    ("天", -21.71, 538.61, 557.06, BIG_COLORS[0]),
    ("枢", 492.00, 549.82, 547.92, BIG_COLORS[1]),
    ("恒", 995.60, 549.20, 546.13, BIG_COLORS[2]),
]
TAGLINES = [
    ("Essential", 1792.00, 586.75, 104.11),
    ("Resilient", 1792.00, 498.26, 71.68),
    ("Serene", 1792.00, 437.33, 71.68),
]
BLOCK = (1536.0, 105.472, 512.0, 512.0)


def extract_fonts(svg_text):
    """从原稿 @font-face 提取 WOFF2 → 内存 TTFont，同时完成转曲所需字形。"""
    fonts = {}
    for m in re.finditer(r"@font-face\s*\{([^}]*)\}", svg_text, re.S):
        body = m.group(1)
        fam = re.search(r"font-family:\s*'([^']+)'", body).group(1)
        b64 = re.search(r"url\('data:[^;]+;base64,([^']+)'\)", body).group(1)
        raw = base64.b64decode(b64)
        tmp = "/tmp/_ts_font_%s.woff2" % fam
        with open(tmp, "wb") as f:
            f.write(raw)
        f = TTFont(tmp)
        f.flavor = None
        fonts[fam] = f
    return fonts


def text_path(font, text, x, y, size, anchor="start", baseline="alphabetic"):
    cmap = font.getBestCmap()
    hmtx = font["hmtx"]
    upem = font["head"].unitsPerEm
    scale = size / upem
    widths = [hmtx[cmap[ord(ch)]][0] * scale for ch in text]
    total = sum(widths)
    if anchor == "middle":
        cx = x - total / 2.0
    elif anchor == "end":
        cx = x - total
    else:
        cx = x
    # hanging 基线：取 hhea.ascent 近似（CJK 字体避免顶部裁切）
    by = y + (font["hhea"].ascent * scale if baseline == "hanging" else 0.0)
    glyphs = font.getGlyphSet()
    parts = []
    for ch, adv in zip(text, widths):
        gname = cmap[ord(ch)]
        pen = SVGPathPen(glyphs, ntos=lambda v: ("%.2f" % v).rstrip("0").rstrip("."))
        tpen = TransformPen(pen, (scale, 0, 0, -scale, cx, by))
        glyphs[gname].draw(tpen)
        d = pen.getCommands()
        if d:
            parts.append(d)
        cx += adv
    return " ".join(parts)


def mark_path(font):
    """派生简化单色标：原稿“天”字同一轮廓，紧包围盒，无副标/背景。"""
    cmap = font.getBestCmap()
    gname = cmap[ord("天")]
    from fontTools.pens.boundsPen import BoundsPen
    bp = BoundsPen(font.getGlyphSet())
    font.getGlyphSet()[gname].draw(bp)
    xmin, ymin, xmax, ymax = bp.bounds
    pad = 60  # 统一留白，64px 下不贴边
    vb_x, vb_y = xmin - pad, -(ymax + pad)
    vb_w, vb_h = (xmax - xmin) + 2 * pad, (ymax - ymin) + 2 * pad
    glyphs = font.getGlyphSet()
    pen = SVGPathPen(glyphs, ntos=lambda v: ("%.1f" % v).rstrip("0").rstrip("."))
    tpen = TransformPen(pen, (1, 0, 0, -1, 0, 0))
    glyphs[gname].draw(tpen)
    return pen.getCommands(), (vb_x, vb_y, vb_w, vb_h)


def build_svg(paths_by_group, bg=None, cream_block=False, tagline_fill=None, width=2048, height=617.472):
    """朴素扁平结构：最多两层 <g>，无 style/defs/mask/text/元数据。"""
    out = ['<?xml version="1.0" encoding="UTF-8"?>',
           '<svg xmlns="http://www.w3.org/2000/svg" width="%s" height="%s" viewBox="0 0 %s %s">' % (width, height, width, height)]
    if bg:
        out.append('  <rect width="%s" height="%s" fill="%s"/>' % (width, height, bg))
    if cream_block:
        x, y, w, h = BLOCK
        out.append('  <rect x="%s" y="%.2f" width="%s" height="%s" fill="%s"/>' % (x, y, w, h, BLOCK_BG))
    for fill, d in paths_by_group:
        if d:
            out.append('  <path fill="%s" d="%s"/>' % (fill, d))
    out.append("</svg>")
    return "\n".join(out) + "\n"


def main():
    with open(ORIG, encoding="utf-8") as f:
        orig = f.read()
    fonts = extract_fonts(orig)
    f_ling = fonts["EndfieldFont"]       # 天枢恒 几何斜切字形（汉仪菱心体）
    f_harmony = fonts["HarmonyOSBlack"]  # 副标英文
    f_harmony_sc = fonts["HarmonyOSSCBlack"]  # 紫枢联合

    # 原稿视觉（转曲）：小字、主字、右侧奶油白块+镂空副标（烘焙为底色字，视觉等价）
    small_d = text_path(f_harmony_sc, SMALL_TEXT[0], SMALL_TEXT[1], SMALL_TEXT[2],
                        SMALL_TEXT[3], SMALL_TEXT[6], SMALL_TEXT[5])
    big_groups = [(t[4], text_path(f_ling, t[0], t[1], t[2], t[3])) for t in BIG_TEXTS]
    tag_groups = []
    for word, x, y, size in TAGLINES:
        tag_groups.append((MINT_BG, text_path(f_harmony, word, x, y, size, "middle")))

    outlined = build_svg(
        [("rgba(255,255,255,0.89)", small_d)] + big_groups + tag_groups,
        bg=MINT_BG, cream_block=True,
    )
    with open(os.path.join(ROOT, "tianshu-heng-outlined.svg"), "w", encoding="utf-8") as f:
        f.write(outlined)

    # 透明底调配版：几何不变，仅换单色；不含背景/奶油块/多色（供弱解析/单色场景）
    def transparent(color):
        groups = [(color, small_d)] + [(color, d) for _, d in big_groups]
        groups += [(color, text_path(f_harmony, w, x, y, s, "middle")) for w, x, y, s in TAGLINES]
        # 合并为一条 path，扁平无嵌套
        merged = " ".join(d for _, d in groups)
        return build_svg([(color, merged)])

    for name, color in (("tianshu-heng-transparent-dark.svg", VIOLET_DEEP),
                        ("tianshu-heng-transparent-light.svg", CREAM)):
        with open(os.path.join(ROOT, name), "w", encoding="utf-8") as f:
            f.write(transparent(color))

    # 简化单色标：由“天”字轮廓派生，供 GRUB 64×64 / 小图标
    md, (vx, vy, vw, vh) = mark_path(f_ling)
    for name, color in (("tianshu-heng-mark-mono.svg", VIOLET_DEEP),
                        ("tianshu-heng-mark-light.svg", CREAM)):
        svg = ('<?xml version="1.0" encoding="UTF-8"?>\n'
               '<svg xmlns="http://www.w3.org/2000/svg" width="512" height="512" viewBox="%s %s %s %s">\n'
               '  <path fill="%s" d="%s"/>\n</svg>\n') % (round(vx, 1), round(vy, 1), round(vw, 1), round(vh, 1), color, md)
        with open(os.path.join(ROOT, name), "w", encoding="utf-8") as f:
            f.write(svg)

    # PNG 导出（cairosvg）
    import cairosvg
    outdir = os.path.join(ROOT, "png")
    os.makedirs(outdir, exist_ok=True)
    jobs = [
        ("tianshu-heng-outlined.svg", "tianshu-heng-outlined-%d.png", [2048, 1024, 512]),
        ("tianshu-heng-transparent-dark.svg", "tianshu-heng-transparent-dark-%d.png", [1024, 512, 256]),
        ("tianshu-heng-transparent-light.svg", "tianshu-heng-transparent-light-%d.png", [1024, 512, 256]),
        ("tianshu-heng-mark-mono.svg", "tianshu-heng-mark-mono-%d.png", [64, 128, 256, 512]),
        ("tianshu-heng-mark-light.svg", "tianshu-heng-mark-light-%d.png", [64, 128, 256, 512]),
    ]
    for src, pattern, sizes in jobs:
        for size in sizes:
            cairosvg.svg2png(url=os.path.join(ROOT, src),
                             write_to=os.path.join(outdir, pattern % size),
                             output_width=size)
    print("logo assets generated")


if __name__ == "__main__":
    main()
