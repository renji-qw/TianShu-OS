/* SPDX-License-Identifier: MIT
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 日期：2026
 * 作用：native C 骨架模块（codec）：分层接口的最小可编译实现
 * 能否删除：可删（规划中骨架）
 * 为什么：当前 CI 不编译 ctest、产品入口不调用；删除不影响现有 ISO，但为未来接入保留
 *
 * 职责：`ENABLED=0/1` 形式的最小配置值判定。
 * 所属层：codec
 */
#include "codec/config.h"
#include <string.h>
/** @brief 判定配置值是否为启用的 "1"。
 *  @param value 配置值字符串；NULL 视为非法。
 *  @return 1 启用；0 禁用或非法（不做 trim，大小写敏感）。
 */
int ts_config_enabled(const char *value){ return value && strcmp(value,"1")==0 ? 1 : 0; }
