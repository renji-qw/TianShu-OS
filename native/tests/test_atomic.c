/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 测试：模块骨架的最小可编译验证。
 * 契约：两次自增后读回必须为 2（relaxed 计数契约）。 */
#include "util/atomic.h"
int main(void){ ts_atomic_u32_t a; a.v=0; ts_atomic_inc(&a); ts_atomic_inc(&a);
 return ts_atomic_load(&a)==2u?0:1; }
