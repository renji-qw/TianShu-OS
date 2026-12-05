/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 */
#include "util/log.h"
#include <string.h>
void ts_log_init(ts_log_ring_t *l){ l->pos=0; memset(l->buf,0,sizeof l->buf); }
void ts_log_write(ts_log_ring_t *l, const char *s){
    while(*s){ l->buf[l->pos++ % TS_LOG_RING_BYTES]=*s++; }
}
size_t ts_log_len(const ts_log_ring_t *l){ return l->pos<TS_LOG_RING_BYTES?l->pos:TS_LOG_RING_BYTES; }
