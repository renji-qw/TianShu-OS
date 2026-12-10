/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 测试：模块骨架的最小可编译验证。
 * 契约：ASCII 文本宽度等于字节数。 */
#include "codec/raster.h"
int main(void){ return ts_raster_text_width("abc")==3?0:1; }
