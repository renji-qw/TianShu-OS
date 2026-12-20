/* SPDX-License-Identifier: MIT
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 日期：2026
 * 作用：native C 骨架模块（mm）：分层接口的最小可编译实现
 * 能否删除：可删（规划中骨架）
 * 为什么：当前 CI 不编译 ctest、产品入口不调用；删除不影响现有 ISO，但为未来接入保留
 *
 * 职责：静态内存池类型与接口声明。
 * 所属层：mm
 */
#ifndef TS_MM_POOL_H
#define TS_MM_POOL_H
#include <stddef.h>
#include "tianshu_const.h"
/* 内存池骨架：预分配固定块，静态数组不 malloc。
 * TODO(实现思路): 需要细粒度回收时扩展——
 *   1) 把单一 used 水位改为空闲块位图（bitmap），支持任意块单独释放；
 *   2) 分配策略先 best-fit，碎片超阈值时整理压缩存活块；
 *   3) 对齐要求写进 ts_pool_alloc 契约（当前仅 1 字节对齐），
 *      新增 ts_pool_alloc_aligned(p, n, align) 供 8/16 字节场景。 */
typedef struct ts_pool {
    unsigned char chunks[TS_POOL_CHUNK_BYTES];
    size_t used;
} ts_pool_t;
void  ts_pool_init(ts_pool_t *p);
void *ts_pool_alloc(ts_pool_t *p, size_t n); /* NULL=oom */
void  ts_pool_reset(ts_pool_t *p);
#endif
