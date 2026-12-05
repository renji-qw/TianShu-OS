/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 */
#include "drv/framebuffer.h"
#include <sys/stat.h>
#include <stdio.h>
int ts_fb_probe(const char *node){ struct stat st; return node && stat(node,&st)==0 ? 1 : 0; }
void ts_fb_info(const char *node, char *out, size_t cap){
    if(!out||cap==0) return;
    snprintf(out,cap,"fb:%s:%d", node?node:"none", ts_fb_probe(node));
}
