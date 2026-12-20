// SPDX-License-Identifier: MIT
// Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
// 日期：2026
// 作用：Rust 侧 ABI 镜像反序列化回显，与 C 侧逐字段比对
// 能否删除：可删（建议保留）
// 为什么：仅 ABI 对齐校验工具，不进产品 ISO；删除不影响构建，但失去 C/Rust 一致性检查
//
// Rust 侧 ABI 镜像：由 native/include/tianshu.h 的 TS_Blackboard 一次性生成
// 并在 ALIGN.md 登记（构建期无 bindgen 时采用一次性生成，禁止手写第二份常量）。
// 只做 ABI 反序列化回显，逐字段数值契约与 C 侧 align_dump 比对（容差 1e-6）。
//!
//! 契约：布局由 `native/include/tianshu.h` 的 `TS_Blackboard` 一次性生成并登记
//! 于 ALIGN.md；本工具不运行任何动力学方程，也不作为算法等价证据。字段增删/
//! 改序必须同步头文件与 evidence/align_input.bin，否则 align_test 逐字段 diff 失败。

use std::env;
use std::fs;
use std::io::{self, Write};

/// `TS_Blackboard` 的 Rust 镜像：11×f32 + 1×u8 + 3 字节填充，小端、4 字节对齐，共 48B。
/// 字段顺序即 C 侧内存顺序，`_pad` 只为对齐，不含语义。
#[repr(C)]
#[derive(Copy, Clone)]
struct TsBlackboard {
    dt: f32, cpu_usage: f32, mem_usage: f32, io_usage: f32,
    cpu_temp: f32, load_avg: f32, k_val: f32, lambda: f32,
    pi: f32, memory_i: f32, glia_x: f32,
    trigger_cleanup: u8, _pad: [u8; 3],
}

fn main() {
    let path = env::args().nth(1).expect("usage: align_dump <input.bin>");
    let raw = fs::read(&path).expect("read failed");
    assert_eq!(raw.len(), std::mem::size_of::<TsBlackboard>(), "size mismatch");
    // SAFETY: raw 长度为 sizeof，且 TsBlackboard 为 repr(C) 纯 POD（无指针/引用），
    // 由 tianshu.h 结构镜像生成，字段均为 f32/u8，按 C ABI 布局逐字节读入。
    let b: TsBlackboard = unsafe { std::ptr::read_unaligned(raw.as_ptr() as *const TsBlackboard) };
    let mut out = io::BufWriter::new(io::stdout().lock());
    macro_rules! f { ($name:expr, $v:expr) => { writeln!(out, "{}:{:.6}", $name, $v).unwrap(); }; }
    f!("dt", b.dt); f!("cpu_usage", b.cpu_usage); f!("mem_usage", b.mem_usage);
    f!("io_usage", b.io_usage); f!("cpu_temp", b.cpu_temp); f!("load_avg", b.load_avg);
    f!("k_val", b.k_val); f!("lambda", b.lambda); f!("pi", b.pi);
    f!("memory_i", b.memory_i); f!("glia_x", b.glia_x);
    writeln!(out, "trigger_cleanup:{}", b.trigger_cleanup).unwrap();
}
