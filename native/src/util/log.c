/* SPDX-License-Identifier: MIT
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 日期：2026
 * 作用：native C 骨架模块（util）：分层接口的最小可编译实现
 * 能否删除：可删（规划中骨架）
 * 为什么：当前 CI 不编译 ctest、产品入口不调用；删除不影响现有 ISO，但为未来接入保留
 *
 * 职责：定长日志环的覆盖写与长度查询；不分配、不回绕行边界。
 * 所属层：util
 */
#include "util/log.h"
#include <string.h>
/** @brief 清空日志环并将写指针归零。
 *  @param l 日志环对象，调用方保证非空。
 */
void ts_log_init(ts_log_ring_t *l){ l->pos=0; memset(l->buf,0,sizeof l->buf); }
/** @brief 逐字节覆盖写日志，满后回绕覆盖最旧内容。
 *  @param l 日志环；@param s 以 NUL 结尾的字符串（NULL 会解引用，调用方保证非空）。
 *  @note 不保证行边界，也不在末尾补 NUL。
 */
void ts_log_write(ts_log_ring_t *l, const char *s){
    while(*s){ l->buf[l->pos++ % TS_LOG_RING_BYTES]=*s++; }
}
/** @brief 已写入的字节数（含回绕前的历史量）。
 *  @param l 日志环。
 *  @return 上限 TS_LOG_RING_BYTES（缓冲容量）。
 */
size_t ts_log_len(const ts_log_ring_t *l){ return l->pos<TS_LOG_RING_BYTES?l->pos:TS_LOG_RING_BYTES; }
