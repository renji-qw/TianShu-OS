/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 *
 * 职责：单调时间接口声明。
 * 所属层：util
 */
#ifndef TS_UTIL_TIME_H
#define TS_UTIL_TIME_H
/* 单调时间源骨架：返回毫秒，供事件循环节拍使用。 */
long long ts_now_ms(void);
#endif
