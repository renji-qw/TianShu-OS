/* SPDX-License-Identifier: MIT
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 日期：2026
 * 作用：native C 骨架模块（codec）：分层接口的最小可编译实现
 * 能否删除：可删（规划中骨架）
 * 为什么：当前 CI 不编译 ctest、产品入口不调用；删除不影响现有 ISO，但为未来接入保留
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
