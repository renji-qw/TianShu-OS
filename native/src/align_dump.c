/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 */
#include "ipc/align_io.h"
#include <stdio.h>
/* 与 Rust bin/align_dump.rs 同输入逐字段回显，供 diff 比对。 */
int main(int argc, char **argv){
    if(argc<2){ fprintf(stderr,"usage: align_dump <input.bin>\n"); return 2; }
    TS_Blackboard b;
    if(ts_align_read(argv[1],&b)!=0){ fprintf(stderr,"read failed\n"); return 3; }
    return ts_align_dump(&b, stdout);
}
