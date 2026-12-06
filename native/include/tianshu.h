/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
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
 */
typedef struct ts_blackboard {
    float    dt;             /* 采样间隔 */
    float    cpu_usage;      /* CPU 占用 0..1 */
    float    mem_usage;      /* 内存占用 0..1 */
    float    io_usage;       /* IO 占用 0..1 */
    float    cpu_temp;       /* CPU 温度 摄氏度 */
    float    load_avg;       /* 负载均值 0..1 */
    float    k_val;          /* 方程 1 输出 */
    float    lambda;         /* 方程 2 输出 */
    float    pi;             /* 方程 3 输出 */
    float    memory_i;       /* 方程 4 输出 */
    float    glia_x;         /* 方程 5 输出 */
    uint8_t  trigger_cleanup;/* 触发标志：0/1 */
    uint8_t  _pad[3];        /* 对齐填充，供 C/Rust 布局一致 */
} TS_Blackboard;

/* 一批事件：热路径一次调用交一批数据，禁止一个点一次跨 FFI。 */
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
