/* SPDX-License-Identifier: MIT
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 日期：2026
 * 作用：native C 骨架模块（util）：分层接口的最小可编译实现
 * 能否删除：可删（规划中骨架）
 * 为什么：当前 CI 不编译 ctest、产品入口不调用；删除不影响现有 ISO，但为未来接入保留
 *
 * 职责：环缓冲类型与接口声明。
 * 所属层：util
 */
#ifndef TS_UTIL_RING_H
#define TS_UTIL_RING_H
#include <stddef.h>
#include "tianshu_const.h"
/* 定长无锁环缓冲骨架：单生产者单消费者。业务逻辑留 TODO。
 * TODO(实现思路): 接入真实事件流时扩展——
 *   1) 若跨线程使用，head/tail 改 _Atomic 并加 acquire/release 内存序（当前骨架外层同步）；
 *   2) 支持批量入队/出队 ts_ring_push_n/pop_n，减少热路径逐点调用开销；
 *   3) 与 Rust core 的 mpsc 中断链对齐时，明确本环是 SPSC 还是改用 MPSC 变体。 */
typedef struct ts_ring {
    float   buf[TS_RING_CAPACITY_DEFAULT];
    size_t  head;
    size_t  tail;
} ts_ring_t;
void  ts_ring_init(ts_ring_t *r);
int   ts_ring_push(ts_ring_t *r, float v);   /* 0=ok, -1=full */
int   ts_ring_pop(ts_ring_t *r, float *out); /* 0=ok, -1=empty */
size_t ts_ring_used(const ts_ring_t *r);
#endif
