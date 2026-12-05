/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 */
#include "util/ring.h"
void ts_ring_init(ts_ring_t *r){ r->head=0; r->tail=0; }
int ts_ring_push(ts_ring_t *r, float v){
    size_t n=(r->head+1)%TS_RING_CAPACITY_DEFAULT;
    if(n==r->tail) return -1;
    r->buf[r->head]=v; r->head=n; return 0;
}
int ts_ring_pop(ts_ring_t *r, float *out){
    if(r->tail==r->head) return -1;
    *out=r->buf[r->tail]; r->tail=(r->tail+1)%TS_RING_CAPACITY_DEFAULT; return 0;
}
size_t ts_ring_used(const ts_ring_t *r){
    return (r->head>=r->tail)?(r->head-r->tail):(TS_RING_CAPACITY_DEFAULT-r->tail+r->head);
}
