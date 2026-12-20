/* SPDX-License-Identifier: MIT
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 日期：2026
 * 作用：native C 骨架模块（mm）：分层接口的最小可编译实现
 * 能否删除：可删（规划中骨架）
 * 为什么：当前 CI 不编译 ctest、产品入口不调用；删除不影响现有 ISO，但为未来接入保留
 *
 * 职责：回收水位判定接口声明。
 * 所属层：mm
 */
#ifndef TS_MM_RECLAIM_H
#define TS_MM_RECLAIM_H
#include "tianshu_const.h"
/* 缓存回收骨架（1G 内存那条线）：给出是否触及水位的判定。
 * 实际 MADV_DONTNEED 回收在 Rust core 的 ReserveRegion 中执行，C 侧不重写。 */
int ts_reclaim_need(unsigned int avail_mib);
#endif
