/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 测试：模块骨架的最小可编译验证。
 * 契约：小分配成功；复位后可分配整池；满池返回 NULL。 */
#include "mm/pool.h"
int main(void){
    ts_pool_t p; ts_pool_init(&p);
    void *q = ts_pool_alloc(&p, 16);
    if(!q) return 1;
    ts_pool_reset(&p);
    return ts_pool_alloc(&p, TS_POOL_CHUNK_BYTES) ? 0 : 2;
}
