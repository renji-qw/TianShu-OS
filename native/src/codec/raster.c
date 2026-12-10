/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 *
 * 职责：文本显示宽度计算（ASCII 基线，1 字节 1 列）；不做字形渲染。
 * 所属层：codec
 */
#include "codec/raster.h"
/** @brief 返回文本显示宽度（ASCII 基线：每字节 1 列）。
 *  @param text 以 NUL 结尾的字符串；NULL 返回 0。
 *  @return 列数；多字节 UTF-8 目前按字节计，属已知限制。
 */
size_t ts_raster_text_width(const char *text){
    if(!text) return 0;
    size_t n=0; while(text[n]) ++n; return n; /* ASCII 基线：1 列/字符 */
}
