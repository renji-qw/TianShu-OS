/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 */
#include "codec/raster.h"
size_t ts_raster_text_width(const char *text){
    if(!text) return 0;
    size_t n=0; while(text[n]) ++n; return n; /* ASCII 基线：1 列/字符 */
}
