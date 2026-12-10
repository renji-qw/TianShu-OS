/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 *
 * 职责：输入探测接口声明。
 * 所属层：drv
 */
#ifndef TS_DRV_INPUT_H
#define TS_DRV_INPUT_H
/* 输入设备探测骨架：evdev 节点存在性。
 * TODO: 具体按键映射/事件翻译待业务逻辑确定。 */
int ts_input_probe(const char *node);
#endif
