/* SPDX-License-Identifier: MIT
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 日期：2026
 * 作用：native C 骨架模块（codec）：分层接口的最小可编译实现
 * 能否删除：可删（规划中骨架）
 * 为什么：当前 CI 不编译 ctest、产品入口不调用；删除不影响现有 ISO，但为未来接入保留
 *
 * 职责：栅格/字体接口声明。
 * 所属层：codec
 */
#ifndef TS_CODEC_RASTER_H
#define TS_CODEC_RASTER_H
#include <stddef.h>
/* 栅格/字体骨架：布局文本行，不做实际字形渲染（避免缺字形方框）。
 * TODO(实现思路): 定稿字体落地后（assets/tianshu-font.ttf，须 OFL 授权）——
 *   1) 引入自由字体栅格化（如 stb_truetype），按 UTF-8 码点查字形度量；
 *   2) ts_raster_text_width 由「每字节 1 列」升级为逐码点累加 advance，
 *      消除多字节 UTF-8 按字节计数的已知偏差；
 *   3) 缺字形统一回退到 .notdef，不渲染方框，保持当前"不刺目"约束。 */
size_t ts_raster_text_width(const char *text);
#endif
