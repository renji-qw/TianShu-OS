/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 *
 * 职责：原子计数类型与接口声明。
 * 所属层：util
 */
#ifndef TS_UTIL_ATOMIC_H
#define TS_UTIL_ATOMIC_H
#include <stdint.h>
#include <stdatomic.h>
/* 原子计数骨架：C11 _Atomic。业务写入点留 TODO。 */
typedef struct ts_atomic_u32 { _Atomic uint32_t v; } ts_atomic_u32_t;
void     ts_atomic_inc(ts_atomic_u32_t *a);
uint32_t ts_atomic_load(const ts_atomic_u32_t *a);
#endif
