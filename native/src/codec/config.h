/* SPDX-License-Identifier: MIT
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 日期：2026
 * 作用：native C 骨架模块（codec）：分层接口的最小可编译实现
 * 能否删除：可删（规划中骨架）
 * 为什么：当前 CI 不编译 ctest、产品入口不调用；删除不影响现有 ISO，但为未来接入保留
 *
 * 职责：配置解析接口声明。
 * 所属层：codec
 */
#ifndef TS_CODEC_CONFIG_H
#define TS_CODEC_CONFIG_H
/* 配置解析骨架：只解析 ENABLED=0/1 形式。
 * TODO(实现思路): 待业务确定键表后，扩展为 key=value 解析器——
 *   1) 增加 ts_config_get(const char *key, char *out, size_t cap) 按 key 查值；
 *   2) 类型化取值（bool/int/string）统一走 strtol + errno 校验，拒绝越界与垃圾尾字符；
 *   3) 配置项集中到 tianshu_const.h，禁止在调用处散落字符串字面量。 */
int ts_config_enabled(const char *value); /* 1=enabled, 0=disabled/invalid */
#endif
