/* SPDX-License-Identifier: MIT
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 日期：2026
 * 作用：native C 骨架模块（ipc）：分层接口的最小可编译实现
 * 能否删除：可删（规划中骨架）
 * 为什么：当前 CI 不编译 ctest、产品入口不调用；删除不影响现有 ISO，但为未来接入保留
 *
 * 职责：FFI 桥：只做 ABI 结构/批量转换与定长写回，不承载算法；五组方程在 Rust core，本文件不重写。
 * 所属层：ipc
 */
#include "ipc/ffi.h"
#include <string.h>

/* UNSAFE 边界 1：读取调用方传入的 batch 指针。
 * 原因：batch 由 Rust 侧构造并跨 FFI 传入，C 无法验证其生命周期；
 *       契约要求调用方保证指针在本次调用期间有效，这里只读不写。 */
/** @brief 消费一批事件：只计数/校验，不做动力学。
 *  @param batch 调用方构造的事件批；NULL 返回 code=-1。
 *  @return code=0 且 consumed=本批条目数；code=-1 表示参数为空。
 *  @note CONTRACT：一次调用交一批（TS_EventBatch），热路径不逐点往返。
 */
TS_ABIMappingResult ts_ffi_map_batch(const TS_EventBatch *batch){
    TS_ABIMappingResult r; r.code=0; r.consumed=0;
    if(!batch){ r.code=-1; return r; }
    /* UNSAFE 边界 2：按 count 遍历 batch->kinds/values。
     * 原因：这两个数组由调用方提供，长度契约由 TS_EventBatch.count 表达；
     *       C 侧不分配、不缓存，仅在本次调用内只读消费，避免悬垂引用。 */
    for(size_t i=0;i<batch->count;++i){
        if(batch->kinds && batch->values){
            /* 仅计数与拷贝数值，不做动力学计算（方程在 Rust core）。 */
            (void)batch->kinds[i]; (void)batch->values[i];
        }
        ++r.consumed;
    }
    return r;
}

/* UNSAFE 边界 3：把黑板字节序写入调用方缓冲区。
 * 原因：out 由调用方提供，cap 由契约给出；C 仅按 sizeof 写定长结构，
 *       不越界（cap 不足时返回错误），不做字节序转换（x86-64 小端基线）。 */
/** @brief 把黑板按小端内存布局定长写回调用方缓冲。
 *  @param bb 黑板源结构；@param out 目标缓冲；@param cap 目标容量。
 *  @return 0 成功；-1 参数为空或 cap < sizeof(TS_Blackboard)（不越界写）。
 *  @note 仅 memcpy，不做字节序转换（x86-64 小端基线）。
 */
int ts_ffi_blackboard_to_bytes(const TS_Blackboard *bb, unsigned char *out, size_t cap){
    if(!bb||!out||cap<sizeof(TS_Blackboard)) return -1;
    memcpy(out, bb, sizeof(TS_Blackboard));
    return 0;
}
