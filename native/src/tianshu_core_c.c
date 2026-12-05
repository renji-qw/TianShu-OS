/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 *
 * tianshu-core-c - 轻量版 C 实现的进程入口骨架。
 * 功能未定处只留最小可编译骨架 + TODO；不重写 Rust core 的五组方程/黑板语义。
 * 部署：轻量版 ISO 落 /usr/local/bin/tianshu-core-c（0755），完整版不装。
 */
#include "tianshu.h"
#include "tianshu_const.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static void print_version(void){
    printf("tianshu-core-c %s\n", TIANSHU_ABI_VERSION);
}

int main(int argc, char **argv){
    if(argc>=2 && (strcmp(argv[1],"--version")==0 || strcmp(argv[1],"-V")==0)){
        print_version();
        return 0;
    }
    /* TODO: 采集/计算/动作/超度四类事件循环的业务语义留 Rust core 对齐后确定。
     * 当前仅提供可编译入口与版本回显，不构成既成业务逻辑。 */
    fprintf(stderr, "[tianshu-core-c] %s skeleton: event loop TODO\n", TIANSHU_ABI_VERSION);
    return 0;
}
