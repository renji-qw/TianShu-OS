/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 *
 * 职责：定长 SPSC 环缓冲的入队/出队/计数骨架。
 * 所属层：util
 */
#include "util/ring.h"
/** @brief 复位读写指针（不触碰缓冲内容）。
 *  @param r 环对象，调用方保证非空。
 */
void ts_ring_init(ts_ring_t *r){ r->head=0; r->tail=0; }
/** @brief 入队一个 float。
 *  @param r 环对象；@param v 待写入值。
 *  @return 0 成功；-1 已满（保留一格空位以区分满/空）。
 *  @note 单生产者单消费者；本骨架不加内存序/原子，跨线程使用需外层同步。
 */
int ts_ring_push(ts_ring_t *r, float v){
    size_t n=(r->head+1)%TS_RING_CAPACITY_DEFAULT;
    if(n==r->tail) return -1;
    r->buf[r->head]=v; r->head=n; return 0;
}
/** @brief 出队一个 float。
 *  @param r 环对象；@param out 非空输出指针（调用方保证）。
 *  @return 0 成功；-1 空。
 */
int ts_ring_pop(ts_ring_t *r, float *out){
    if(r->tail==r->head) return -1;
    *out=r->buf[r->tail]; r->tail=(r->tail+1)%TS_RING_CAPACITY_DEFAULT; return 0;
}
/** @brief 当前元素个数（含回绕情况）。
 *  @param r 环对象。
 *  @return [0, TS_RING_CAPACITY_DEFAULT-1]。
 */
size_t ts_ring_used(const ts_ring_t *r){
    return (r->head>=r->tail)?(r->head-r->tail):(TS_RING_CAPACITY_DEFAULT-r->tail+r->head);
}
