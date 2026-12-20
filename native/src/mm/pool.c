/* SPDX-License-Identifier: MIT
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 日期：2026
 * 作用：native C 骨架模块（mm）：分层接口的最小可编译实现
 * 能否删除：可删（规划中骨架）
 * 为什么：当前 CI 不编译 ctest、产品入口不调用；删除不影响现有 ISO，但为未来接入保留
 *
 * 职责：定长静态内存池的切分与复位；不调用 malloc。
 * 所属层：mm
 */
#include "mm/pool.h"
/** @brief 复位水位（只改 used，不清零 chunks）。
 *  @param p 池对象，调用方保证非空。
 *  @note 不清零是刻意行为：内容生命周期由调用方管理。
 */
void ts_pool_init(ts_pool_t *p){ p->used=0; }
/** @brief 从池中切出 n 字节。
 *  @param p 池对象；@param n 请求字节数。
 *  @return 指向池内连续空间的指针（1 字节对齐，不保证 8 字节对齐）；
 *          剩余空间不足返回 NULL（不移动已有块，不复用空洞）。
 */
void *ts_pool_alloc(ts_pool_t *p, size_t n){
    if(p->used+n>TS_POOL_CHUNK_BYTES) return NULL;
    void *r=&p->chunks[p->used]; p->used+=n; return r;
}
/** @brief 复位水位，使全部容量可重新切分。
 *  @param p 池对象，调用方保证非空。
 */
void ts_pool_reset(ts_pool_t *p){ p->used=0; }
