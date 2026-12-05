/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 */
#include "ipc/align_io.h"
#include <string.h>
/* 读固定 48 字节布局；不足则失败。契约：小端、4 字节对齐、11 float + 1 byte + 3 pad。 */
int ts_align_read(const char *path, TS_Blackboard *out){
    if(!path||!out) return -1;
    FILE *f=fopen(path,"rb"); if(!f) return -2;
    unsigned char raw[sizeof(TS_Blackboard)];
    size_t got=fread(raw,1,sizeof raw,f); fclose(f);
    if(got!=sizeof raw) return -3;
    memcpy(out,raw,sizeof raw);
    return 0;
}
/* 输出与 Rust 端逐字段一致：name=value，float %.6f，flag %u。 */
int ts_align_dump(const TS_Blackboard *b, FILE *fp){
    if(!b||!fp) return -1;
    fprintf(fp,"dt:%.6f\n",b->dt);
    fprintf(fp,"cpu_usage:%.6f\n",b->cpu_usage);
    fprintf(fp,"mem_usage:%.6f\n",b->mem_usage);
    fprintf(fp,"io_usage:%.6f\n",b->io_usage);
    fprintf(fp,"cpu_temp:%.6f\n",b->cpu_temp);
    fprintf(fp,"load_avg:%.6f\n",b->load_avg);
    fprintf(fp,"k_val:%.6f\n",b->k_val);
    fprintf(fp,"lambda:%.6f\n",b->lambda);
    fprintf(fp,"pi:%.6f\n",b->pi);
    fprintf(fp,"memory_i:%.6f\n",b->memory_i);
    fprintf(fp,"glia_x:%.6f\n",b->glia_x);
    fprintf(fp,"trigger_cleanup:%u\n",(unsigned)b->trigger_cleanup);
    return 0;
}
