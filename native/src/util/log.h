/* SPDX-License-Identifier: MIT
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 日期：2026
 * 作用：native C 骨架模块（util）：分层接口的最小可编译实现
 * 能否删除：可删（规划中骨架）
 * 为什么：当前 CI 不编译 ctest、产品入口不调用；删除不影响现有 ISO，但为未来接入保留
 *
 * 职责：日志环类型与接口声明。
 * 所属层：util
 */
#ifndef TS_UTIL_LOG_H
#define TS_UTIL_LOG_H
#include <stddef.h>
#include "tianshu_const.h"
/* 日志环骨架：覆盖写，不分配。日志格式策略留 TODO。
 * TODO(实现思路): 需要结构化输出时扩展——
 *   1) 定义日志级别（DEBUG/INFO/WARN/ERROR）与前缀，ts_log_write 增加 level 参数；
 *   2) 每条写入前补单调递增序号与单调时钟戳（复用 util/time 的 CLOCK_MONOTONIC）；
 *   3) 输出仍走覆盖环，不分配、不回绕行边界的现有约束保持不变。 */
typedef struct ts_log_ring { char buf[TS_LOG_RING_BYTES]; size_t pos; } ts_log_ring_t;
void ts_log_init(ts_log_ring_t *l);
void ts_log_write(ts_log_ring_t *l, const char *s);
size_t ts_log_len(const ts_log_ring_t *l);
#endif
