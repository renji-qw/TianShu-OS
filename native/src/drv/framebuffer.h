/* SPDX-License-Identifier: MIT
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 日期：2026
 * 作用：native C 骨架模块（drv）：分层接口的最小可编译实现
 * 能否删除：可删（规划中骨架）
 * 为什么：当前 CI 不编译 ctest、产品入口不调用；删除不影响现有 ISO，但为未来接入保留
 *
 * 职责：帧缓冲探测接口声明。
 * 所属层：drv
 */
#ifndef TS_DRV_FRAMEBUFFER_H
#define TS_DRV_FRAMEBUFFER_H
#include <stddef.h>
/* 帧缓冲探测骨架：只提供设备节点存在性探测，不绘制（栅格在 codec）。
 * TODO(实现思路): 需要在 fb 上直接输出时扩展——
 *   1) ioctl FBIOGET_VSCREENINFO 取 xres/yres/bits_per_pixel；
 *   2) ioctl FBIOGET_FSCREENINFO 取 smem_len 与可视/虚拟屏跨距；
 *   3) ts_fb_info 摘要补上分辨率与位深，绘制仍留 codec 层，本层只报能力。 */
int  ts_fb_probe(const char *node);   /* 1=present, 0=absent */
void ts_fb_info(const char *node, char *out, size_t cap);
#endif
