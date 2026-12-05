/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 测试：对应模块骨架的最小可编译验证。 */
#include "codec/config.h"
int main(void){ return (ts_config_enabled("1")==1 && ts_config_enabled("0")==0)?0:1; }
