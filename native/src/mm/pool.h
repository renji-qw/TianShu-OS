/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 *
 * 职责：静态内存池类型与接口声明。
 * 所属层：mm
 */
#ifndef TS_MM_POOL_H
#define TS_MM_POOL_H
#include <stddef.h>
#include "tianshu_const.h"
/* 内存池骨架：预分配固定块，静态数组不 malloc。
 * TODO: 块分配策略与回收待业务逻辑确定。 */
typedef struct ts_pool {
    unsigned char chunks[TS_POOL_CHUNK_BYTES];
    size_t used;
} ts_pool_t;
void  ts_pool_init(ts_pool_t *p);
void *ts_pool_alloc(ts_pool_t *p, size_t n); /* NULL=oom */
void  ts_pool_reset(ts_pool_t *p);
#endif
