/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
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
