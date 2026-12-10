/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 *
 * 职责：栅格/字体接口声明。
 * 所属层：codec
 */
#ifndef TS_CODEC_RASTER_H
#define TS_CODEC_RASTER_H
#include <stddef.h>
/* 栅格/字体骨架：布局文本行，不做实际字形渲染（避免缺字形方框）。
 * TODO: 字体来源与渲染策略待定；当前只算文本宽度。 */
size_t ts_raster_text_width(const char *text);
#endif
