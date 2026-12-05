/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 */
#include "drv/block.h"
#include <sys/stat.h>
int ts_block_probe(const char *node){ struct stat st; return node && stat(node,&st)==0 ? 1 : 0; }
