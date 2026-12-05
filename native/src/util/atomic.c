/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 */
#include "util/atomic.h"
void ts_atomic_inc(ts_atomic_u32_t *a){ atomic_fetch_add_explicit(&a->v,1u,memory_order_relaxed); }
uint32_t ts_atomic_load(const ts_atomic_u32_t *a){ return atomic_load_explicit(&a->v,memory_order_relaxed); }
