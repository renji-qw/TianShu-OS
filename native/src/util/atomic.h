/* SPDX-License-Identifier: MIT
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 日期：2026
 * 作用：native C 骨架模块（util）：分层接口的最小可编译实现
 * 能否删除：可删（规划中骨架）
 * 为什么：当前 CI 不编译 ctest、产品入口不调用；删除不影响现有 ISO，但为未来接入保留
 *
 * 职责：原子计数类型与接口声明。
 * 所属层：util
 */
#ifndef TS_UTIL_ATOMIC_H
#define TS_UTIL_ATOMIC_H
#include <stdint.h>
#include <stdatomic.h>
/* 原子计数骨架：C11 _Atomic。业务写入点留 TODO。
 * TODO(实现思路): 接入事件循环时扩展——
 *   1) 在采集/计算各组的计数点调用 ts_atomic_inc 替代普通自增，作为可观测指标；
 *   2) 需要读-改-写语义时加 ts_atomic_fetch_add / ts_atomic_cas，
 *      明确内存序（计数用 memory_order_relaxed，含同步用 acquire/release）；
 *   3) 指标导出走现有 FFI 回显，不自造输出通道。 */
typedef struct ts_atomic_u32 { _Atomic uint32_t v; } ts_atomic_u32_t;
void     ts_atomic_inc(ts_atomic_u32_t *a);
uint32_t ts_atomic_load(const ts_atomic_u32_t *a);
#endif
