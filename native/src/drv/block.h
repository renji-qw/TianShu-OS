/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 *
 * 职责：块设备探测接口声明。
 * 所属层：drv
 */
#ifndef TS_DRV_BLOCK_H
#define TS_DRV_BLOCK_H
/* 块设备探测骨架：virtio-blk / 通用块节点存在性。
 * TODO: 分区表解析与快照挂载待业务逻辑确定。 */
int ts_block_probe(const char *node);
#endif
