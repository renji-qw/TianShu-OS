/* SPDX-License-Identifier: MIT
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 日期：2026
 * 作用：C 侧 ABI 层与外围骨架的常量唯一来源
 * 能否删除：不可删
 * 为什么：构建或 ABI 契约的核心，删除后无法编译/无法出 ISO
 *
 * tianshu_const.h - 常量唯一来源（C 侧）。
 *
 * 注意：五组方程的动力学常量（K_FLOOR / K_CEIL / LAMBDA_INIT / 各权重）
 * 属于 Rust core 的语义，不在本文件重复定义——本文件只放 ABI 层与外围
 * 骨架使用的常量。Rust 侧如需 ABI 常量，由 tianshu.h / 本头生成绑定，
 * 禁止在 Rust 代码中手写第二份。
 */
#ifndef TIANSHU_CONST_H
#define TIANSHU_CONST_H

#include <stddef.h>

/* 环缓冲默认容量（条目数），util/ring 使用。 */
#define TS_RING_CAPACITY_DEFAULT 256u

/* 日志环默认容量（字节），util/log 使用。 */
#define TS_LOG_RING_BYTES 4096u

/* 内存池预分配页大小（字节），mm/pool 使用。 */
#define TS_POOL_CHUNK_BYTES 65536u

/* 1G 内存线的回收水位（MiB）：可用内存低于此值触发轻量回收。
 * 具体判定与看门狗逻辑属 Rust core / memguard，这里仅作为骨架阈值常量。 */
#define TS_RECLAIM_WATERMARK_MIB 1024u

/* ABI 比较容差（float 绝对误差）：align_test 与 Rust 逐字段比对使用。
 * 量纲随字段而定（多为无量纲/摄氏度），此处按“最大可接受绝对偏差”解释。 */
#define TS_ALIGN_EPSILON 1e-6f

#endif /* TIANSHU_CONST_H */
