/* SPDX-License-Identifier: MIT
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 日期：2026
 * 作用：native 模块骨架的最小可编译验证测试
 * 能否删除：可删（规划中骨架）
 * 为什么：当前 CI 不编译 ctest、产品入口不调用；删除不影响现有 ISO，但为未来接入保留
 * 测试：模块骨架的最小可编译验证。
 * 契约：两次自增后读回必须为 2（relaxed 计数契约）。 */
#include "util/atomic.h"
int main(void){ ts_atomic_u32_t a; a.v=0; ts_atomic_inc(&a); ts_atomic_inc(&a);
 return ts_atomic_load(&a)==2u?0:1; }
