/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 测试：对应模块骨架的最小可编译验证。 */
#include "drv/framebuffer.h"
int main(void){ char b[64]; ts_fb_info("/dev/null",b,sizeof b); return b[0]?0:1; }
