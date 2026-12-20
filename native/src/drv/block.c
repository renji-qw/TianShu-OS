/* SPDX-License-Identifier: MIT
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 日期：2026
 * 作用：native C 骨架模块（drv）：分层接口的最小可编译实现
 * 能否删除：可删（规划中骨架）
 * 为什么：当前 CI 不编译 ctest、产品入口不调用；删除不影响现有 ISO，但为未来接入保留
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
