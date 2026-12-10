/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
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
