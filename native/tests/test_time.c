/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 测试：对应模块骨架的最小可编译验证。 */
#include "util/time.h"
int main(void){ long long a=ts_now_ms(), b=ts_now_ms(); return (b>=a)?0:1; }
