/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 *
 * 职责：环缓冲类型与接口声明。
 * 所属层：util
 */
#ifndef TS_UTIL_RING_H
#define TS_UTIL_RING_H
#include <stddef.h>
#include "tianshu_const.h"
/* 定长无锁环缓冲骨架：单生产者单消费者。业务逻辑留 TODO。 */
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
