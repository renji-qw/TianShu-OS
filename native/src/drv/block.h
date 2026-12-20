/* SPDX-License-Identifier: MIT
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 日期：2026
 * 作用：native C 骨架模块（drv）：分层接口的最小可编译实现
 * 能否删除：可删（规划中骨架）
 * 为什么：当前 CI 不编译 ctest、产品入口不调用；删除不影响现有 ISO，但为未来接入保留
 *
 * 职责：块设备探测接口声明。
 * 所属层：drv
 */
#ifndef TS_DRV_BLOCK_H
#define TS_DRV_BLOCK_H
/* 块设备探测骨架：virtio-blk / 通用块节点存在性。
 * TODO(实现思路): 进入安装器/快照流程时扩展——
 *   1) stat 确认节点为块设备后，读首扇区判 GPT/MBR 签名；
 *   2) 解析分区表，返回分区起始扇区与文件系统类型；
 *   3) 快照挂载由上层按挂接点调用，本层只提供探测与分区元数据，
 *      不直接 mount，避免与 Calamares 的挂载流程竞争。 */
int ts_block_probe(const char *node);
#endif
