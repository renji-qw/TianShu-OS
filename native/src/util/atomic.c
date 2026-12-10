/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 *
 * 职责：C11 原子计数的 relaxed 自增与读取。
 * 所属层：util
 */
#include "util/atomic.h"
/** @brief relaxed 自增（仅计数用途，不建立同步关系）。
 *  @param a 原子计数对象，调用方保证非空。
 */
void ts_atomic_inc(ts_atomic_u32_t *a){ atomic_fetch_add_explicit(&a->v,1u,memory_order_relaxed); }
/** @brief relaxed 读取当前计数。
 *  @param a 原子计数对象。
 *  @return 读取瞬间的值（无 happens-before 保证）。
 */
uint32_t ts_atomic_load(const ts_atomic_u32_t *a){ return atomic_load_explicit(&a->v,memory_order_relaxed); }
