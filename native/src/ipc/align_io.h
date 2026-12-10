/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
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
