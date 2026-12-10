/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 *
 * 职责：可用内存水位判定；实际 MADV_DONTNEED 回收在 Rust core。
 * 所属层：mm
 */
#include "mm/reclaim.h"
/** @brief 判断可用内存是否低于 1G 水位（TS_RECLAIM_WATERMARK_MIB）。
 *  @param avail_mib 当前可用内存（MiB）。
 *  @return 1 需回收，0 不需要。
 *  @note 只做判定；真正的 MADV_DONTNEED 在 Rust core 执行。
 */
int ts_reclaim_need(unsigned int avail_mib){ return avail_mib < TS_RECLAIM_WATERMARK_MIB ? 1 : 0; }
