/* SPDX-License-Identifier: MIT
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 日期：2026
 * 作用：native 模块骨架的最小可编译验证测试
 * 能否删除：可删（规划中骨架）
 * 为什么：当前 CI 不编译 ctest、产品入口不调用；删除不影响现有 ISO，但为未来接入保留
 * 测试：模块骨架的最小可编译验证。
 * 契约：摘要非空（探测逻辑不崩溃）。 */
#include "drv/framebuffer.h"
int main(void){ char b[64]; ts_fb_info("/dev/null",b,sizeof b); return b[0]?0:1; }
