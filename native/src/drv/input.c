/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 *
 * 职责：输入设备节点探测（evdev 存在性）；不做按键映射/事件翻译。
 * 所属层：drv
 */
#include "drv/input.h"
#include <sys/stat.h>
/** @brief 判断 evdev 输入节点是否存在。
 *  @param node 设备路径；NULL 视为不存在。
 *  @return 1 存在，0 不存在。
 */
int ts_input_probe(const char *node){ struct stat st; return node && stat(node,&st)==0 ? 1 : 0; }
