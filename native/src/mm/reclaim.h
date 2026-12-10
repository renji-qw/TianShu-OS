/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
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
