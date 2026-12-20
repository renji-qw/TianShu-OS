/* SPDX-License-Identifier: MIT
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 日期：2026
 * 作用：native C 骨架模块（util）：分层接口的最小可编译实现
 * 能否删除：可删（规划中骨架）
 * 为什么：当前 CI 不编译 ctest、产品入口不调用；删除不影响现有 ISO，但为未来接入保留
 *
 * 职责：单调时间接口声明。
 * 所属层：util
 */
#ifndef TS_UTIL_TIME_H
#define TS_UTIL_TIME_H
/* 单调时间源骨架：返回毫秒，供事件循环节拍使用。 */
long long ts_now_ms(void);
#endif
