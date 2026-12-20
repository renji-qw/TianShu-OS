/* SPDX-License-Identifier: MIT
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 日期：2026
 * 作用：native C 骨架模块（util）：分层接口的最小可编译实现
 * 能否删除：可删（规划中骨架）
 * 为什么：当前 CI 不编译 ctest、产品入口不调用；删除不影响现有 ISO，但为未来接入保留
 *
 * 职责：单调时钟毫秒读数（CLOCK_MONOTONIC）。
 * 所属层：util
 */
#define _POSIX_C_SOURCE 199309L
#include "util/time.h"
#include <time.h>
/** @brief 单调时钟毫秒数。
 *  @return 自开机以来的毫秒数；不受系统时间调整影响，可安全用于间隔计算。
 */
long long ts_now_ms(void){
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC,&ts);
    return (long long)ts.tv_sec*1000LL + ts.tv_nsec/1000000LL;
}
