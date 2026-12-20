/* SPDX-License-Identifier: MIT
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 日期：2026
 * 作用：native C 骨架模块（ipc）：分层接口的最小可编译实现
 * 能否删除：可删（规划中骨架）
 * 为什么：当前 CI 不编译 ctest、产品入口不调用；删除不影响现有 ISO，但为未来接入保留
 *
 * 职责：align 工具 I/O：48 字节 ABI 的反序列化与逐字段回显；不跑方程、不作为算法等价证据。
 * 所属层：ipc
 */
#include "ipc/align_io.h"
#include <string.h>
/* 读固定 48 字节布局；不足则失败。契约：小端、4 字节对齐、11 float + 1 byte + 3 pad。 */
/** @brief 读入固定 48 字节 ABI 结构（小端、4 字节对齐）。
 *  @param path 输入文件路径；@param out 输出结构。
 *  @return 0 成功；-1 参数为空；-2 打开失败；-3 长度不等于 sizeof(TS_Blackboard)。
 *  @note CONTRACT：只做反序列化，不校验数值合法性、不跑方程。
 */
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
/** @brief 逐字段回显：name=value，float 用 %.6f，flag 用 %u。
 *  @param b 待回显结构；@param fp 输出流。
 *  @return 0 成功；-1 参数为空。
 *  @note 输出格式必须与 Rust 侧一致，否则双端 diff 失败。
 */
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
