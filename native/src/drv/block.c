/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 *
 * 职责：块设备节点探测；不做分区表解析与快照挂载。
 * 所属层：drv
 */
#include "drv/block.h"
#include <sys/stat.h>
/** @brief 判断块设备节点是否存在。
 *  @param node 设备路径（virtio-blk/SATA 等）；NULL 视为不存在。
 *  @return 1 存在，0 不存在。
 */
int ts_block_probe(const char *node){ struct stat st; return node && stat(node,&st)==0 ? 1 : 0; }
