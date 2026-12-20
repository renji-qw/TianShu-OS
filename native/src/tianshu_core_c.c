/* SPDX-License-Identifier: MIT
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 日期：2026
 * 作用：native C 骨架模块（入口）：分层接口的最小可编译实现
 * 能否删除：可删（规划中骨架）
 * 为什么：当前 CI 不编译 ctest、产品入口不调用；删除不影响现有 ISO，但为未来接入保留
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

/** @brief 打印 "tianshu-core-c <ABI 版本>"。 */
static void print_version(void){
    printf("tianshu-core-c %s\n", TIANSHU_ABI_VERSION);
}

/** @brief 进程入口：当前只处理 --version/-V，其余打印骨架提示。
 *  @return 0（骨架阶段恒为 0；事件循环语义待与 Rust core 对齐后实现）。
 */
int main(int argc, char **argv){
    if(argc>=2 && (strcmp(argv[1],"--version")==0 || strcmp(argv[1],"-V")==0)){
        print_version();
        return 0;
    }
    /* TODO(实现思路): 采集/计算/动作/超度四类事件循环待与 Rust core 对齐后实现——
     *   1) 采集组：读 /proc 遥测写入黑板输入字段（复用 drv 探测与 codec 解析）；
     *   2) 计算组：按固定节拍调用五组方程，输出 K/λ/Π/I/X 与清理触发位；
     *   3) 动作组：读黑板触发位，经 FFI 批量下发事件（TS_EventBatch）；
     *   4) 超度组：收到清理中断后对预留区做 MADV_DONTNEED。
     *   五组方程语义仍以 Rust core 为准，本文件只做进程骨架，不重写方程。
     *   当前仅提供可编译入口与版本回显，不构成既成业务逻辑。 */
    fprintf(stderr, "[tianshu-core-c] %s skeleton: event loop TODO\n", TIANSHU_ABI_VERSION);
    return 0;
}
