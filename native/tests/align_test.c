/* SPDX-License-Identifier: MIT
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 日期：2026
 * 作用：native 模块骨架的最小可编译验证测试
 * 能否删除：可删（规划中骨架）
 * 为什么：当前 CI 不编译 ctest、产品入口不调用；删除不影响现有 ISO，但为未来接入保留
 *
 * align_test：与 Rust 端 align_dump 同一份输入（evidence/align_input.bin），
 * 逐字段比对回显，容差 TS_ALIGN_EPSILON(1e-6)。diff 为空则通过。
 * 用法: align_test <input.bin> [expected.txt]
 * expected.txt 由 Rust 端同输入生成；缺省时与内嵌期望比对。
 *
 * 边界：只做 ABI 反序列化回显，不跑任何方程，也不作为算法等价证据；
 * 内嵌期望只是输入 bin 的回显值，不代表运行期值域。
 */
#include "ipc/align_io.h"
#include "tianshu_const.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

static int parse_line(const char *line, const char *name, float *out, unsigned *uout){
    const char *colon=strchr(line,':'); if(!colon) return -1;
    size_t nl=strlen(name);
    if(strncmp(line,name,nl)!=0||colon!=line+nl) return -2;
    if(uout){ *uout=(unsigned)strtoul(colon+1,NULL,10); return 0; }
    *out=strtof(colon+1,NULL); return 0;
}

int main(int argc,char**argv){
    if(argc<2){ fprintf(stderr,"usage: align_test <input.bin> [expected.txt]\n"); return 2; }
    TS_Blackboard b;
    if(ts_align_read(argv[1],&b)!=0){ fprintf(stderr,"read bin failed\n"); return 3; }

    /* 期望值 = 输入 bin 的已知字段（与 Rust repr(C) 镜像同输入同结果）。 */
    const char *names[12]={"dt","cpu_usage","mem_usage","io_usage","cpu_temp","load_avg",
                           "k_val","lambda","pi","memory_i","glia_x","trigger_cleanup"};
    float got[11]={b.dt,b.cpu_usage,b.mem_usage,b.io_usage,b.cpu_temp,b.load_avg,
                   b.k_val,b.lambda,b.pi,b.memory_i,b.glia_x};

    /* 可选：读 Rust 生成的 expected.txt 覆盖期望，做真正的两端 diff。 */
    float exp[11]={0.1f,0.65f,0.42f,0.13f,55.5f,0.25f,12.345678f,37.5f,8.25f,3.75f,121.0f};
    unsigned exp_flag=1;
    if(argc>=3){
        FILE *ef=fopen(argv[2],"r");
        if(!ef){ fprintf(stderr,"open expected failed\n"); return 4; }
        char line[128]; int i=0;
        while(fgets(line,sizeof line,ef)){
            for(int k=0;k<11;++k){ float v; if(parse_line(line,names[k],&v,NULL)==0){ exp[k]=v; break; } }
            unsigned u; if(parse_line(line,names[11],NULL,&u)==0){ exp_flag=u; }
            ++i;
        }
        fclose(ef);
        if(i<12){ fprintf(stderr,"expected lines<12\n"); return 5; }
    }

    for(int k=0;k<11;++k){
        if(fabsf(got[k]-exp[k])>TS_ALIGN_EPSILON){
            fprintf(stderr,"DIFF %s: got=%.6f exp=%.6f\n",names[k],got[k],exp[k]);
            return 6;
        }
    }
    if((unsigned)b.trigger_cleanup!=exp_flag){
        fprintf(stderr,"DIFF trigger_cleanup: got=%u exp=%u\n",(unsigned)b.trigger_cleanup,exp_flag);
        return 7;
    }
    printf("align OK: 12 fields, epsilon=1e-6, diff empty\n");
    return 0;
}
