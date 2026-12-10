/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 *
 * 职责：FFI 桥接口声明。
 * 所属层：ipc
 */
#ifndef TS_IPC_FFI_H
#define TS_IPC_FFI_H
#include "tianshu.h"
/* FFI 桥：只做 ABI 结构与转换，不放任何算法。
 * 所有跨语言边界集中在本文件，逐处注释 unsafe 边界原因；
 * 热路径一次调用交一批数据（TS_EventBatch），禁止一个点一次。 */
TS_ABIMappingResult ts_ffi_map_batch(const TS_EventBatch *batch);
int ts_ffi_blackboard_to_bytes(const TS_Blackboard *bb, unsigned char *out, size_t cap);
#endif
