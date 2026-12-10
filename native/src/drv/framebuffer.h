/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 *
 * 职责：帧缓冲探测接口声明。
 * 所属层：drv
 */
#ifndef TS_DRV_FRAMEBUFFER_H
#define TS_DRV_FRAMEBUFFER_H
#include <stddef.h>
/* 帧缓冲探测骨架：只提供设备节点存在性探测，不绘制（栅格在 codec）。
 * TODO: 具体 fb var/screeninfo 解析待业务逻辑确定。 */
int  ts_fb_probe(const char *node);   /* 1=present, 0=absent */
void ts_fb_info(const char *node, char *out, size_t cap);
#endif
