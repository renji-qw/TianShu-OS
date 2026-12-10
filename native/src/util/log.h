/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 *
 * 职责：日志环类型与接口声明。
 * 所属层：util
 */
#ifndef TS_UTIL_LOG_H
#define TS_UTIL_LOG_H
#include <stddef.h>
#include "tianshu_const.h"
/* 日志环骨架：覆盖写，不分配。日志格式策略留 TODO。 */
typedef struct ts_log_ring { char buf[TS_LOG_RING_BYTES]; size_t pos; } ts_log_ring_t;
void ts_log_init(ts_log_ring_t *l);
void ts_log_write(ts_log_ring_t *l, const char *s);
size_t ts_log_len(const ts_log_ring_t *l);
#endif
