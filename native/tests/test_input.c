/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 测试：模块骨架的最小可编译验证。
 * 契约：存在节点为 1，不存在为 0。 */
#include "drv/input.h"
int main(void){ return (ts_input_probe("/dev/null")==1 && ts_input_probe("/no/such")==0)?0:1; }
