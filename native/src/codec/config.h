/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 *
 * 职责：配置解析接口声明。
 * 所属层：codec
 */
#ifndef TS_CODEC_CONFIG_H
#define TS_CODEC_CONFIG_H
/* 配置解析骨架：只解析 ENABLED=0/1 形式。
 * TODO: 更丰富的键与类型待业务逻辑确定。 */
int ts_config_enabled(const char *value); /* 1=enabled, 0=disabled/invalid */
#endif
