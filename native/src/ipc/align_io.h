/* SPDX-License-Identifier: MIT
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 日期：2026
 * 作用：native C 骨架模块（ipc）：分层接口的最小可编译实现
 * 能否删除：可删（规划中骨架）
 * 为什么：当前 CI 不编译 ctest、产品入口不调用；删除不影响现有 ISO，但为未来接入保留
 *
 * 职责：align 工具 I/O 接口声明。
 * 所属层：ipc
 */
#ifndef TS_IPC_ALIGN_IO_H
#define TS_IPC_ALIGN_IO_H
#include <stdio.h>
#include "tianshu.h"
/* align 工具：读/写 48 字节 ABI 结构，逐字段回显（与 Rust 端同格式）。
 * 只做 ABI 反序列化回显，不运行任何方程。 */
int ts_align_read(const char *path, TS_Blackboard *out); /* 需 tianshu.h */
int ts_align_dump(const TS_Blackboard *bb, FILE *fp);
#endif
