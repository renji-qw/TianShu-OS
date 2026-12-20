/* SPDX-License-Identifier: MIT
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 日期：2026
 * 作用：native 模块骨架的最小可编译验证测试
 * 能否删除：可删（规划中骨架）
 * 为什么：当前 CI 不编译 ctest、产品入口不调用；删除不影响现有 ISO，但为未来接入保留
 * 测试：模块骨架的最小可编译验证。
 * 契约：已存在节点探测为 1，不存在为 0。 */
#include "drv/block.h"
int main(void){ return (ts_block_probe("/dev/null")==1 && ts_block_probe("/no/such")==0)?0:1; }
