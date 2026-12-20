/* SPDX-License-Identifier: MIT
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 日期：2026
 * 作用：C/Rust 共用 ABI 的唯一来源（结构体、枚举、字节序）
 * 能否删除：不可删
 * 为什么：构建或 ABI 契约的核心，删除后无法编译/无法出 ISO
 *
 * tianshu.h - 对外总头：C / Rust 共用 ABI 的唯一来源。
 *
 * 铁律：
 *   - 结构体 / 枚举 / 字节序只在本文件定义一次；Rust 侧绑定由本文件生成，
 *     禁止在别处手抄第二份常量或结构体布局。
 *   - 五组方程、中宫黑板语义、K/Lambda/Pi 等动力学常量一律留在 Rust core
 *     (core/src/main.rs)，本头只描述对外可观察到的数值契约与 ABI 布局。
 *   - 字段顺序 / 类型 / 宽度必须与 native/align/rust/src/main.rs 的 #[repr(C)]
 *     镜像逐项一致（C 侧 dump 见 native/src/align_dump.c）；align_test 以
 *     evidence/align_input.bin 逐字段校验。
 */
#ifndef TIANSHU_H
#define TIANSHU_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ABI 版本串：与 Cargo.toml / CMakeLists.txt 当前版本值一致。 */
#define TIANSHU_ABI_VERSION "1.0.3-beta"

/* 字节序契约：对外 ABI 一律小端（little-endian），与 x86-64 基线一致。 */
#define TIANSHU_ABI_ENDIAN_LITTLE 1

/* 事件类型：只描述对外传入的事件种类，不含动力学语义。 */
typedef enum ts_event_kind {
    TS_EVT_NONE = 0,
    TS_EVT_INPUT = 1,
    TS_EVT_BLOCK = 2,
    TS_EVT_TIMER = 3,
    TS_EVT_CLEANUP = 4
} ts_event_kind_t;

/*
 * 黑板镜像（Blackboard）。字段顺序与 core/src/main.rs 的 struct Blackboard
 * 一一对应：前 6 项为采集输入，随后 5 项为动力学输出，末项为触发标志。
 * Rust bool 为 1 字节，故 trigger_cleanup 用 uint8_t；整结构按 4 字节对齐，
 * sizeof(TS_Blackboard) == 48。
 *
 * CONTRACT: 唯一 ABI 来源。Rust 侧（native/align/rust/src/main.rs）的
 * #[repr(C)] TsBlackboard 由本结构生成并登记于 ALIGN.md；不得另抄一份。
 * 字节序：小端（见 TIANSHU_ABI_ENDIAN_LITTLE）；偏移量按 4 字节对齐排布。
 * 改字段必须同步：Rust 镜像、evidence/align_input.bin、align_expected.txt。
 */
typedef struct ts_blackboard {
    float    dt;             /* offset=0  单位 s    采样间隔；采集组写，计算/动作组读 */
    float    cpu_usage;      /* offset=4  0..1      CPU 占用；采集组写，计算组读 */
    float    mem_usage;      /* offset=8  0..1      内存占用；采集组写，计算/动作组读 */
    float    io_usage;       /* offset=12 0..1      IO 等待占比；采集组写，计算组读 */
    float    cpu_temp;       /* offset=16 ℃        温度（钳 -40..150）；采集组写，计算组读 */
    float    load_avg;       /* offset=20 0..1      1 分钟负载/核数；采集组写，计算组读 */
    float    k_val;          /* offset=24 无量纲    压力指数；计算组写，动作组读 */
    float    lambda;         /* offset=28 无量纲    痛觉值 0..100；计算组写，动作组读 */
    float    pi;             /* offset=32 无量纲    涌现权重 ≥0；计算组写，动作组读 */
    float    memory_i;       /* offset=36 无量纲    预测强度；计算组写，动作组读 */
    float    glia_x;         /* offset=40 无量纲    胶质激活 0..324；计算组写，动作组读 */
    uint8_t  trigger_cleanup;/* offset=44 0/1       清理指令；计算组写，动作组读 */
    uint8_t  _pad[3];        /* offset=45..47       对齐填充，无语义，必须为 0 */
} TS_Blackboard;

/* CONTRACT: 一次调用交一批数据（TS_EventBatch），热路径不逐点往返 FFI。 */
/* 一批事件：kinds/values/count 由调用方提供，调用期间必须有效；C 侧只读。 */
typedef struct ts_event_batch {
    const ts_event_kind_t *kinds;
    const float           *values;
    size_t                 count;
} TS_EventBatch;

/* 一次 FFI 调用的返回契约：仅 ABI 转换，不承载算法。 */
typedef struct ts_abi_result {
    int32_t code;      /* 0 成功，非 0 为错误码 */
    uint32_t consumed; /* 本批处理掉的条目数 */
} TS_ABIMappingResult;

#ifdef __cplusplus
}
#endif

#endif /* TIANSHU_H */
