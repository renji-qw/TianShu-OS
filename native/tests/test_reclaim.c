/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 测试：模块骨架的最小可编译验证。
 * 契约：低于水位返回 1，高于返回 0。 */
#include "mm/reclaim.h"
int main(void){ return (ts_reclaim_need(512)==1 && ts_reclaim_need(2048)==0)?0:1; }
