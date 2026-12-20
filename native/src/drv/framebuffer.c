/* SPDX-License-Identifier: MIT
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 日期：2026
 * 作用：native C 骨架模块（drv）：分层接口的最小可编译实现
 * 能否删除：可删（规划中骨架）
 * 为什么：当前 CI 不编译 ctest、产品入口不调用；删除不影响现有 ISO，但为未来接入保留
 *
 * 职责：帧缓冲设备节点探测与一行摘要输出；不做绘制（栅格/字形在 codec 层）。
 * 所属层：drv
 */
#include "drv/framebuffer.h"
#include <sys/stat.h>
#include <stdio.h>
/** @brief 判断帧缓冲设备节点是否存在。
 *  @param node 设备路径（如 /dev/fb0）；NULL 视为不存在。
 *  @return 1 存在，0 不存在。
 */
int ts_fb_probe(const char *node){ struct stat st; return node && stat(node,&st)==0 ? 1 : 0; }
/** @brief 输出一行 "fb:<node>:<probe>" 摘要（纯 ASCII）。
 *  @param node 设备路径，可为 NULL（记 none）。
 *  @param out 输出缓冲；NULL 或 cap==0 时直接返回。
 *  @param cap 缓冲容量（字节），超长由 snprintf 截断。
 *  @return 无。
 */
void ts_fb_info(const char *node, char *out, size_t cap){
    if(!out||cap==0) return;
    snprintf(out,cap,"fb:%s:%d", node?node:"none", ts_fb_probe(node));
}
