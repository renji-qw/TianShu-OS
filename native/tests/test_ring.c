/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 测试：对应模块骨架的最小可编译验证。 */
#include "util/ring.h"
int main(void){
    ts_ring_t r; ts_ring_init(&r); float v = 0.0f;
    if(ts_ring_pop(&r, &v) != -1) return 1;
    if(ts_ring_push(&r, 3.5f) != 0) return 2;
    if(ts_ring_used(&r) != 1) return 3;
    if(ts_ring_pop(&r, &v) != 0 || v != 3.5f) return 4;
    return 0;
}
