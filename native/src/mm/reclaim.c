/* SPDX-License-Identifier: MIT
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 日期：2026
 * 作用：native C 骨架模块（mm）：分层接口的最小可编译实现
 * 能否删除：可删（规划中骨架）
 * 为什么：当前 CI 不编译 ctest、产品入口不调用；删除不影响现有 ISO，但为未来接入保留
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
