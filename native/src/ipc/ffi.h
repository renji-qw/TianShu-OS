/* SPDX-License-Identifier: MIT
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 日期：2026
 * 作用：native C 骨架模块（ipc）：分层接口的最小可编译实现
 * 能否删除：可删（规划中骨架）
 * 为什么：当前 CI 不编译 ctest、产品入口不调用；删除不影响现有 ISO，但为未来接入保留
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
