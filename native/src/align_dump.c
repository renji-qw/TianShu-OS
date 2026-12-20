/* SPDX-License-Identifier: MIT
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 日期：2026
 * 作用：native C 骨架模块（入口）：分层接口的最小可编译实现
 * 能否删除：可删（规划中骨架）
 * 为什么：当前 CI 不编译 ctest、产品入口不调用；删除不影响现有 ISO，但为未来接入保留
 *
 * 职责：C 侧 ABI 回显入口：读 bin → 逐字段打印，仅反序列化，不跑方程。
 * 所属层：入口（非分层模块）
 */
#include "ipc/align_io.h"
#include <stdio.h>
/* 与 Rust bin/align_dump.rs 同输入逐字段回显，供 diff 比对。 */
/** @brief 读 ABI 二进制并逐字段打印到 stdout。
 *  @return 0 成功；2 用法错误；3 读取/长度校验失败。
 *  @note 仅回显，不跑方程、不作为算法等价证据。
 */
int main(int argc, char **argv){
    if(argc<2){ fprintf(stderr,"usage: align_dump <input.bin>\n"); return 2; }
    TS_Blackboard b;
    if(ts_align_read(argv[1],&b)!=0){ fprintf(stderr,"read failed\n"); return 3; }
    return ts_align_dump(&b, stdout);
}
