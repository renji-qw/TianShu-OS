/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 测试：模块骨架的最小可编译验证。
 * 契约：批量事件 consumed 等于 count；定长写回返回 0。 */
#include "ipc/ffi.h"
int main(void){
    ts_event_kind_t k[2]={TS_EVT_INPUT,TS_EVT_TIMER}; float v[2]={1.f,2.f};
    TS_EventBatch b={k,v,2}; TS_ABIMappingResult r=ts_ffi_map_batch(&b);
    if(r.code!=0||r.consumed!=2) return 1;
    TS_Blackboard bb={0}; unsigned char raw[sizeof bb];
    return ts_ffi_blackboard_to_bytes(&bb,raw,sizeof raw)==0?0:2;
}
