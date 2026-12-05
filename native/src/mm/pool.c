/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 */
#include "mm/pool.h"
void ts_pool_init(ts_pool_t *p){ p->used=0; }
void *ts_pool_alloc(ts_pool_t *p, size_t n){
    if(p->used+n>TS_POOL_CHUNK_BYTES) return NULL;
    void *r=&p->chunks[p->used]; p->used+=n; return r;
}
void ts_pool_reset(ts_pool_t *p){ p->used=0; }
