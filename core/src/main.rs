// SPDX-License-Identifier: MIT
// Copyright (C) 2025-2026 紫枢联合组织 / TianShu OS Project
// 日期：2026
// 作用：天枢 core 运行时入口：黑板共享内存 + 四象阵线程 + 五组动力学方程
// 能否删除：不可删
// 为什么：构建或 ABI 契约的核心，删除后无法编译/无法出 ISO
// 硬件级架构：黑板共享内存 + 四组独立状态机 + 中断式事件驱动
//!
//! 职责：天枢 core 运行时入口——中宫黑板（`Blackboard`）加四象阵线程，
//! 由 mpsc 中断链把「计算组判定」与「超度组回收」解耦。
//!
//! 四象阵归属：
//!   - 青龙（采集组）：每 250ms 刷新 cpu/mem/io/load/temp，是黑板输入的**唯一写者**；
//!   - 朱雀（计算组）：每 500ms 调用 `group_dynamics`，是五个输出字段的唯一写者；
//!   - 白虎（动作组）：每 2s 读黑板，`trigger_cleanup` 为真时向清理通道发中断；
//!   - 玄武（超度组）：阻塞在 `rx_cleanup` 上，收到中断对 `ReserveRegion` 做 MADV_DONTNEED。
//!
//! 黑板不变式：
//!   - 六个输入字段理论值域 [0,1]（`cpu_temp` 除外，单位 ℃，钳到 [-40,150]）；
//!   - 五个输出字段非负，`lambda` 另经 `sanitize` 钳到 [0,100]；
//!   - 所有跨线程访问一律经 `Mutex<Blackboard>`，不得跨线程持有裸引用。
//!
//! 边界：K/λ/Π/I/X 的语义与常量只在本模块实现；native/ 的 C 侧只做外围与
//! ABI 回显，不重写方程。五组算式是**有区分度的代数动力学递推**，不是
//! 微分方程/ODE 数值解（见 evidence/dynamics-recheck.md）。

use libc::{c_void, madvise, mlock, munlock, munmap, MADV_DONTNEED, MAP_FAILED};
use std::panic::{catch_unwind, AssertUnwindSafe};
use std::sync::atomic::{AtomicBool, Ordering};
use std::sync::{mpsc, Arc, Mutex};
use std::thread;
use std::time::{Duration, Instant};
use sysinfo::{Components, System};

// ================= 动力学常量（量纲 / 推导 / 值域见各条） =================
// 所有阈值集中于此，方程体内不得再出现魔法数。

/// K 宏观压力指数：K = (cpu + mem + io + load + K_IDLE_BASELINE) / K_TERM_COUNT
/// 量纲：无量纲（四个输入均为 0..1 使用率）
/// K_IDLE_BASELINE = 0.6：完全空闲时的基线压力（原 0.5+0.1 两常数项的等效合项）
/// K_TERM_COUNT = 5：4 个实测输入 + 1 个基线项，分母与加数个数对齐
/// 值域：[(0.6+0)/5, (0.6+4)/5] = [0.12, 0.92]
const K_IDLE_BASELINE: f32 = 0.6;
const K_TERM_COUNT: f32 = 5.0;

/// sanitize 全局钳位（λ 复用）：[K_FLOOR, K_CEIL]
const K_FLOOR: f32 = 0.0;
const K_CEIL: f32 = 100.0;
const LAMBDA_INIT: f32 = 50.0;

/// λ 痛觉退让：lambda = decay(lambda) + PAIN_GAIN · Σ over*
/// LAMBDA_DECAY 量纲 1/s（配 dt 秒）；0.05 对应半衰期 ≈ ln2/0.05 ≈ 13.9 s
/// PAIN_GAIN = 20：每单位超载量的痛觉增益（无量纲）
/// 0.8 / 0.8 / 0.8：cpu / mem / io 使用率超过此值算「超载」
const LAMBDA_DECAY: f32 = 0.05;
const LAMBDA_CEIL: f32 = 100.0;
const PAIN_GAIN: f32 = 20.0;
const PAIN_CPU_THRESHOLD: f32 = 0.8;
const PAIN_MEM_THRESHOLD: f32 = 0.8;
const PAIN_IO_THRESHOLD: f32 = 0.8;
/// 热痛觉：(temp - TEMP_COMFORT_C) / TEMP_PAIN_SPAN 的正部计入
/// TEMP_COMFORT_C = 70 ℃ 起算；TEMP_PAIN_SPAN = 30 ℃ 线性到 1（70→100 ℃）
const TEMP_COMFORT_C: f32 = 70.0;
const TEMP_PAIN_SPAN: f32 = 30.0;

/// Π 涌现权重：Π = PI_BASE · (1 - K) / (1 + λ / PI_LAMBDA_REF)，下界 PI_FLOOR
/// PI_BASE = 10：权重幅值；PI_LAMBDA_REF = 50（= LAMBDA_INIT）使 λ=50 时权重减半
/// PI_FLOOR = 0：权重非负（原 max(1.0) 下限与量纲不符，会把权重压成常数）
/// 值域：K∈[0.12,0.92]、λ∈[0,100] ⇒ Π∈[10·0.08/3, 10·0.88/1] ≈ [0.27, 8.8]
const PI_BASE: f32 = 10.0;
const PI_LAMBDA_REF: f32 = 50.0;
const PI_FLOOR: f32 = 0.0;

/// I 海马体预测：I = Π · decay · ln(1/max(dt, I_MIN_DT) + 1)，沿用同一衰减率
const I_DECAY: f32 = 0.05;
const I_MIN_DT: f32 = 0.1; // dt 下限(s)，防 1/dt 爆炸

/// X 小胶质细胞激活：x_base = mem_pressure + io_pressure；X = x_base²
/// mem_pressure = (mem · X_MEM_GB - X_MEM_THRESHOLD_GB).max(0)，单位 GB
/// io_pressure = (io - X_IO_THRESHOLD).max(0) · X_IO_GAIN，无量纲
/// X_MEM_GB = 16：整机内存假设(GB)；X_MEM_THRESHOLD_GB = 10：起算水位
/// 值域：mem≤1 ⇒ mem_pressure≤6；io≤1 ⇒ io_pressure≤(1-0.6)·30 = 12
///       x_base ≤ 18 ⇒ X ≤ 324
const X_MEM_GB: f32 = 16.0;
const X_MEM_THRESHOLD_GB: f32 = 10.0;
const X_IO_THRESHOLD: f32 = 0.6;
const X_IO_GAIN: f32 = 30.0;

/// 清理触发阈值（均落在真实值域内）
/// X_TRIGGER = 100：X 达 100（对应 x_base ≥ 10，io 主导可达）；落在 [0,324] 内
/// MEM_WATERMARK = 0.90：mem 水位直触，独立于 X
const X_TRIGGER: f32 = 100.0;
const MEM_WATERMARK: f32 = 0.90;

/// 非有限值归零，其余钳到 [K_FLOOR, K_CEIL]。
///
/// 失败/退化语义：NaN、+∞、-∞ 一律返回 0.0（不 panic、不传播 NaN）。
/// λ 复用本函数，故上界取 100（与 `LAMBDA_CEIL` 同值）。
#[inline(always)]
fn sanitize(v: f32) -> f32 {
    if v.is_nan() || v.is_infinite() {
        0.0
    } else {
        v.clamp(K_FLOOR, K_CEIL)
    }
}

// ================= 1. 大黑板 (Blackboard / 共享 SRAM) =================
/// 中宫黑板：字段分为「遥测输入 / 动力学输出 / 事件指令」三组。
/// 写者约定见模块头；跨线程共享由外层 `Arc<Mutex<..>>` 保证，结构体本身不含锁。
struct Blackboard {
    // --- 第一组：遥测输入 ---
    pub dt: f32,
    pub cpu_usage: f32,
    pub mem_usage: f32,
    pub io_usage: f32,
    pub cpu_temp: f32,
    pub load_avg: f32,

    // --- 第二组：动力学计算结果 ---
    pub k_val: f32,
    pub lambda: f32,
    pub pi: f32,
    pub memory_i: f32,
    pub glia_x: f32,

    // --- 第三组：事件触发指令 ---
    pub trigger_cleanup: bool,
}

impl Blackboard {
    fn new() -> Self {
        Self {
            dt: 0.1,
            cpu_usage: 0.0,
            mem_usage: 0.0,
            io_usage: 0.0,
            cpu_temp: 45.0,
            load_avg: 0.0,
            k_val: 0.0,
            lambda: LAMBDA_INIT,
            pi: 1.0,
            memory_i: 0.0,
            glia_x: 0.0,
            trigger_cleanup: false,
        }
    }
}

// ================= 2. 内存保护层 (防炸机制) =================
/// 预留区：匿名私有映射 + 尝试 mlock，用于高压时整块归还物理页。
/// 失败语义：长度为 0 或 mmap 失败返回 None；mlock 失败仅降级（`locked=false`），
/// 不视为致命错误。`Drop` 负责 munlock（若已锁）与 munmap。
struct ReserveRegion {
    ptr: *mut u8,
    len: usize,
    locked: bool,
}

impl ReserveRegion {
    fn new(len: usize) -> Option<Self> {
        if len == 0 {
            return None;
        }
        // SAFETY: mmap 以匿名私有映射申请 len 字节，参数组合合法；返回值在
        // 下方与 MAP_FAILED 比较后才使用，失败路径不会解引用该指针。
        let ptr = unsafe {
            libc::mmap(
                std::ptr::null_mut(),
                len,
                libc::PROT_READ | libc::PROT_WRITE,
                libc::MAP_PRIVATE | libc::MAP_ANONYMOUS,
                -1,
                0,
            ) as *mut u8
        };
        if ptr as *mut c_void == MAP_FAILED {
            return None;
        }
        // SAFETY: ptr 已确认不是 MAP_FAILED，且长度为本次映射的 len；
        // mlock 失败只影响常驻性，不产生别名或越界访问。
        let locked = unsafe { mlock(ptr as *const c_void, len) } == 0;
        Some(Self { ptr, len, locked })
    }

    fn release_pages(&mut self) {
        if self.len == 0 {
            return;
        }
        // SAFETY: 指针与长度来自本结构持有的 mmap 区域，未释放前有效；
        // MADV_DONTNEED 只丢弃物理页，虚拟地址仍可再次访问（读回零页）。
        // INVARIANT: 调用后 `locked` 置 false，因为页已归还、锁不再覆盖原内容。
        unsafe {
            madvise(self.ptr as *mut c_void, self.len, MADV_DONTNEED);
        }
        self.locked = false;
    }

    fn len_mib(&self) -> usize {
        self.len / 1024 / 1024
    }
}

impl Drop for ReserveRegion {
    fn drop(&mut self) {
        if self.ptr.is_null() || self.ptr as *mut c_void == MAP_FAILED {
            return;
        }
        // SAFETY: Drop 中指针仍为本结构所有；locked 为真时与 new() 的 mlock
        // 成对，munmap 长度与 mmap 一致，且此后再无访问。
        unsafe {
            if self.locked {
                munlock(self.ptr as *const c_void, self.len);
            }
            munmap(self.ptr as *mut c_void, self.len);
        }
    }
}

/// 读取 `TIANSHU_RESERVE_MB`（默认 64，上限 1024）并换算为字节。
/// 非法值或缺失时回退默认；上限防止误配置把整机内存锁死。
fn reserve_bytes_from_env() -> usize {
    let mb = std::env::var("TIANSHU_RESERVE_MB")
        .ok()
        .and_then(|s| s.parse::<usize>().ok())
        .unwrap_or(64)
        .min(1024);
    mb * 1024 * 1024
}

// ================= 3. 独立计算函数 (只操作黑板) =================

/// 推进一帧动力学：读输入字段，写回 K/λ/Π/I/X 与清理触发位。
///
/// 纯内存计算，不做 I/O、不阻塞，由计算组在持锁状态下调用。
/// INVARIANT: k_val∈[0.12,0.92]；lambda∈[0,100]；pi≥0；glia_x≥0；
///            trigger_cleanup 只由「X 超阈值」或「mem 过水位」两路置位。
fn group_dynamics(board: &mut Blackboard) {
    // 方程 1：宏观压力指数 K（4 实测输入 + 1 基线项，分母与项数对齐）
    board.k_val =
        (board.cpu_usage + board.mem_usage + board.io_usage + board.load_avg + K_IDLE_BASELINE)
            / K_TERM_COUNT;

    // 方程 2：痛觉退让 λ（保留衰减递推；超载 + 热痛觉注入）
    let over_cpu = (board.cpu_usage - PAIN_CPU_THRESHOLD).max(0.0);
    let over_mem = (board.mem_usage - PAIN_MEM_THRESHOLD).max(0.0);
    let over_io = (board.io_usage - PAIN_IO_THRESHOLD).max(0.0);
    let over_temp = ((board.cpu_temp - TEMP_COMFORT_C) / TEMP_PAIN_SPAN).max(0.0);
    let delta_p = PAIN_GAIN * (over_cpu + over_mem + over_io + over_temp);
    let decayed_lambda = board.lambda * (-LAMBDA_DECAY * board.dt).exp();
    board.lambda = sanitize((decayed_lambda + delta_p).min(LAMBDA_CEIL));

    // 方程 3：涌现权重 Π（随 K、λ 上升而下降；下界 0，量纲相符）
    let raw_pi = PI_BASE * (1.0 - board.k_val) / (1.0 + board.lambda / PI_LAMBDA_REF);
    board.pi = raw_pi.max(PI_FLOOR);

    // 方程 4：海马体预测 I（依赖 Π，故随负载而变，不再只随 dt）
    let freq = 1.0 / board.dt.max(I_MIN_DT);
    let decayed_pi = board.pi * (-I_DECAY * board.dt).exp();
    board.memory_i = decayed_pi * (freq + 1.0).ln();

    // 方程 5：小胶质细胞 X（内存 + IO 压力，平方放大）
    let mem_pressure = (board.mem_usage * X_MEM_GB - X_MEM_THRESHOLD_GB).max(0.0);
    let io_pressure = (board.io_usage - X_IO_THRESHOLD).max(0.0) * X_IO_GAIN;
    let x_base = mem_pressure + io_pressure;
    board.glia_x = x_base * x_base;

    // 清理判定：X 路 OR mem 水位路（两条独立路径，各可单独点亮）
    board.trigger_cleanup = board.glia_x > X_TRIGGER || board.mem_usage > MEM_WATERMARK;
}

/// 从 sysinfo 组件中挑一个 CPU 温度传感器（coretemp/k10temp/tctl/package）。
///
/// @return 摄氏度；无匹配、读数非有限或 ≤0 时回退 45.0，最终钳到 [-40,150]。
fn pick_cpu_temp(comps: &Components) -> f32 {
    let raw = comps
        .list()
        .iter()
        .find(|c| {
            let l = c.label().to_lowercase();
            l.contains("coretemp")
                || l.contains("k10temp")
                || l.contains("tctl")
                || l.contains("cpu")
                || l.contains("package")
        })
        .map(|c| c.temperature())
        .filter(|t| t.is_finite() && *t > 0.0)
        .unwrap_or(45.0);
    raw.clamp(-40.0, 150.0)
}

// ================= io 压力采集（/proc/stat 的 iowait 增量） =================
#[derive(Clone, Copy, Default)]
struct CpuTimes {
    total: f64,
    iowait: f64,
}

/// 解析 /proc/stat 首行 "cpu ..." 的累积 jiffies，返回 (total, iowait)。
/// 字段序：user nice system idle iowait irq softirq steal [guest guest_nice]
/// @return None：无 "cpu " 行或字段不足 4 个（内核格式异常）。
fn parse_cpu_times(stat: &str) -> Option<CpuTimes> {
    let line = stat.lines().find(|l| l.starts_with("cpu "))?;
    let nums: Vec<f64> = line
        .split_whitespace()
        .skip(1)
        .filter_map(|s| s.parse::<f64>().ok())
        .collect();
    if nums.len() < 4 {
        return None;
    }
    let total: f64 = nums.iter().take(8).sum();
    let iowait = *nums.get(4).unwrap_or(&0.0);
    Some(CpuTimes { total, iowait })
}

/// 由两次 CPU 时间快照求 io 使用率 = iowait 增量 / 总增量，钳到 [0,1]。
/// @return 0.0：总增量 ≤0（无时间推进或计数器回绕），避免除零与抖动。
fn io_usage_from_delta(prev: CpuTimes, cur: CpuTimes) -> f32 {
    let d_total = cur.total - prev.total;
    if d_total <= 0.0 {
        return 0.0;
    }
    ((cur.iowait - prev.iowait) / d_total).clamp(0.0, 1.0) as f32
}

// ================= 4. 主控总线 (线程调度与中断触发) =================

fn main() {
    env_logger::Builder::from_env(env_logger::Env::default().default_filter_or("info")).init();

    // 全局运行信号
    let running = Arc::new(AtomicBool::new(true));
    let r = running.clone();
    let _ = ctrlc::set_handler(move || {
        r.store(false, Ordering::SeqCst);
        log::info!("【天枢】收到退出中断信号...");
    });

    // 初始化共享黑板 (Mutex保护)
    let board = Arc::new(Mutex::new(Blackboard::new()));

    // 硬件级中断通道：动作组 -> 清理组
    let (tx_cleanup, rx_cleanup) = mpsc::channel::<()>();

    let mut handles = vec![];

    // ================= 线程 1：采集组 (高频轮询) =================
    let b1 = Arc::clone(&board);
    let r1 = Arc::clone(&running);
    handles.push(thread::spawn(move || {
        let mut sys = System::new_all();
        let mut comps = Components::new_with_refreshed_list();
        let mut last_time = Instant::now();
        // io 压力基线：首次 /proc/stat 快照
        let mut prev_cpu =
            parse_cpu_times(&std::fs::read_to_string("/proc/stat").unwrap_or_default());

        while r1.load(Ordering::SeqCst) {
            let _ = catch_unwind(AssertUnwindSafe(|| {
                sys.refresh_cpu();
                sys.refresh_memory();
                comps.refresh_list();

                let now = Instant::now();
                let dt = now.duration_since(last_time).as_secs_f32();
                last_time = now;

                // 锁外读取 /proc/stat，避免持锁做 I/O
                let stat_now =
                    parse_cpu_times(&std::fs::read_to_string("/proc/stat").unwrap_or_default());

                // 写入黑板（短暂加锁）
                let mut b = b1.lock().unwrap_or_else(|e| e.into_inner());
                b.dt = dt;
                b.cpu_usage = sys.global_cpu_info().cpu_usage() / 100.0;
                b.mem_usage = if sys.total_memory() == 0 {
                    0.0
                } else {
                    sys.used_memory() as f32 / sys.total_memory() as f32
                };
                b.load_avg = (sysinfo::System::load_average().one / 8.0).min(1.0) as f32;
                b.cpu_temp = pick_cpu_temp(&comps);
                // io_usage：本次与上次快照的 iowait 增量占比；无增量则保留旧值
                if let (Some(prev), Some(cur)) = (prev_cpu, stat_now) {
                    b.io_usage = io_usage_from_delta(prev, cur);
                }
                drop(b);
                prev_cpu = stat_now;
            }));
            thread::sleep(Duration::from_millis(250));
        }
    }));

    // ================= 线程 2：动力学计算组 (FSM核心) =================
    let b2 = Arc::clone(&board);
    let r2 = Arc::clone(&running);
    handles.push(thread::spawn(move || {
        while r2.load(Ordering::SeqCst) {
            let _ = catch_unwind(AssertUnwindSafe(|| {
                let mut b = b2.lock().unwrap_or_else(|e| e.into_inner());
                group_dynamics(&mut b); // 算 5 个微积分方程
            }));
            thread::sleep(Duration::from_millis(500));
        }
    }));

    // ================= 线程 3：动作与汇报组 (看门狗) =================
    let b3 = Arc::clone(&board);
    let r3 = Arc::clone(&running);
    let tx = tx_cleanup.clone();
    handles.push(thread::spawn(move || {
        while r3.load(Ordering::SeqCst) {
            let _ = catch_unwind(AssertUnwindSafe(|| {
                let b = b3.lock().unwrap_or_else(|e| e.into_inner());

                log::info!(
                    "【动力学】K:{:.2} | λ:{:.2} | Π:{:.2} | I:{:.2} | X:{:.2} (CPU:{:.1}%, TEMP:{:.1}℃)",
                    b.k_val, b.lambda, b.pi, b.memory_i, b.glia_x, b.cpu_usage * 100.0, b.cpu_temp
                );

                // 满足阈值，拉高中断信号！
                if b.trigger_cleanup {
                    let _ = tx.send(());
                }
            }));
            thread::sleep(Duration::from_secs(2));
        }
    }));

    // ================= 线程 4：物理超度组 (中断驱动) =================
    let r4 = Arc::clone(&running);
    handles.push(thread::spawn(move || {
        let mut region = ReserveRegion::new(reserve_bytes_from_env());

        while r4.load(Ordering::SeqCst) {
            // 阻塞等待中断信号，超时 500ms 醒来检查一下退出标志
            if rx_cleanup.recv_timeout(Duration::from_millis(500)).is_ok() {
                if let Some(ref mut reg) = region {
                    reg.release_pages();
                    log::warn!(
                        "【高压回收】收到事件中断，MADV_DONTNEED 归还 {} MiB。",
                        reg.len_mib()
                    );
                }
            }
        }
    }));

    // 阻塞主线程，等待各个状态机退出
    for handle in handles {
        let _ = handle.join();
    }

    log::info!("【天枢退出】所有线程安全结束，物理内存已释放。");
}

// ================= 单元测试：动力学递推（纯函数，不依赖 sysinfo/线程） =================
// 断言口径：只测「行为与契约」（单调性、区分度、双路可独立触发），
// 不复算同一条公式当期望值；数值细节以常量为准。
#[cfg(test)]
mod tests {
    use super::*;

    fn board(cpu: f32, mem: f32, io: f32, load: f32, dt: f32) -> Blackboard {
        let mut b = Blackboard::new();
        b.cpu_usage = cpu;
        b.mem_usage = mem;
        b.io_usage = io;
        b.load_avg = load;
        b.dt = dt;
        b
    }

    // 契约：非有限输入必须归零，超界必须钳位，合法值原样返回。
    #[test]
    fn sanitize_handles_non_finite_and_clamps() {
        assert_eq!(sanitize(f32::NAN), 0.0);
        assert_eq!(sanitize(f32::INFINITY), 0.0);
        assert_eq!(sanitize(f32::NEG_INFINITY), 0.0);
        assert_eq!(sanitize(-5.0), K_FLOOR);
        assert_eq!(sanitize(200.0), K_CEIL);
        assert_eq!(sanitize(42.5), 42.5);
    }

    // ===== 性质测试：断言「对输入有区分度 / 行为」，不复算同一公式 =====

    // 行为：四项输入单独抬高都应使 K 上升（含此前恒 0 的 io）。
    #[test]
    fn k_responds_to_each_input() {
        // 固定其余输入，单独抬高一项，K 必须可见上升（含 io）。
        let base = {
            let mut b = board(0.2, 0.2, 0.2, 0.2, 0.5);
            group_dynamics(&mut b);
            b.k_val
        };
        for (name, b) in [
            ("cpu", board(0.9, 0.2, 0.2, 0.2, 0.5)),
            ("mem", board(0.2, 0.9, 0.2, 0.2, 0.5)),
            ("io", board(0.2, 0.2, 0.9, 0.2, 0.5)),
            ("load", board(0.2, 0.2, 0.2, 0.9, 0.5)),
        ] {
            let mut b = b;
            group_dynamics(&mut b);
            assert!(
                b.k_val > base + 0.05,
                "K 应随 {name} 上升: base={} got={}",
                base,
                b.k_val
            );
        }
    }

    // 行为：cpu 越过超载阈值后 λ 必须上升。
    #[test]
    fn lambda_rises_with_cpu_overload() {
        let mut idle = board(0.1, 0.1, 0.1, 0.1, 0.5);
        idle.lambda = 10.0;
        group_dynamics(&mut idle);
        let mut hot = board(1.0, 0.1, 0.1, 0.1, 0.5);
        hot.lambda = 10.0;
        group_dynamics(&mut hot);
        assert!(
            hot.lambda > idle.lambda,
            "cpu 超载应抬高 λ: idle={} hot={}",
            idle.lambda,
            hot.lambda
        );
    }

    // 行为：io 越过超载阈值后 λ 必须上升。
    #[test]
    fn lambda_rises_with_io_overload() {
        let mut idle = board(0.1, 0.1, 0.1, 0.1, 0.5);
        idle.lambda = 10.0;
        group_dynamics(&mut idle);
        let mut hot = board(0.1, 0.1, 1.0, 0.1, 0.5);
        hot.lambda = 10.0;
        group_dynamics(&mut hot);
        assert!(
            hot.lambda > idle.lambda,
            "io 超载应抬高 λ: idle={} hot={}",
            idle.lambda,
            hot.lambda
        );
    }

    // 行为：温度必须真正进方程（高温抬高 λ）。
    #[test]
    fn lambda_rises_with_temperature() {
        let mut cool = board(0.2, 0.2, 0.2, 0.2, 0.5);
        cool.lambda = 10.0;
        cool.cpu_temp = 45.0;
        group_dynamics(&mut cool);
        let mut hot = board(0.2, 0.2, 0.2, 0.2, 0.5);
        hot.lambda = 10.0;
        hot.cpu_temp = 100.0;
        group_dynamics(&mut hot);
        assert!(
            hot.lambda > cool.lambda,
            "高温应抬高 λ（温度须进方程）: cool={} hot={}",
            cool.lambda,
            hot.lambda
        );
    }

    // 行为：Π 不得恒常，且随压力升高而下降。
    #[test]
    fn pi_varies_with_load_and_drops_under_stress() {
        let mut low = board(0.05, 0.05, 0.05, 0.05, 0.5);
        low.lambda = 1.0;
        group_dynamics(&mut low);
        let mut high = board(0.95, 0.95, 0.95, 0.95, 0.5);
        high.lambda = 90.0;
        group_dynamics(&mut high);
        assert!(
            (low.pi - high.pi).abs() > 0.1,
            "Π 不应恒定: low={} high={}",
            low.pi,
            high.pi
        );
        assert!(
            low.pi > high.pi,
            "负载升高应降低 Π: low={} high={}",
            low.pi,
            high.pi
        );
    }

    // 行为：固定 dt 下 I 仍随负载变化（不再是 dt 的单值函数）。
    #[test]
    fn memory_i_varies_with_load_at_fixed_dt() {
        let dt = 0.5;
        let mut low = board(0.05, 0.05, 0.05, 0.05, dt);
        low.lambda = 1.0;
        group_dynamics(&mut low);
        let mut high = board(0.95, 0.95, 0.95, 0.95, dt);
        high.lambda = 90.0;
        group_dynamics(&mut high);
        assert!(
            (low.memory_i - high.memory_i).abs() > 0.05,
            "固定 dt 下 I 应随负载变: low={} high={}",
            low.memory_i,
            high.memory_i
        );
    }

    // 行为：X 对 io 压力有响应，不恒为常数。
    #[test]
    fn glia_x_responds_to_io_not_constant() {
        let mut a = board(0.2, 0.2, 0.0, 0.2, 0.5);
        group_dynamics(&mut a);
        let mut b = board(0.2, 0.2, 0.9, 0.2, 0.5);
        group_dynamics(&mut b);
        assert!(
            b.glia_x > a.glia_x + 1.0,
            "io 压力应抬高 X: a={} b={}",
            a.glia_x,
            b.glia_x
        );
    }

    // 契约：mem 未过水位时，X 路可独立点亮清理。
    #[test]
    fn cleanup_triggers_on_io_stress_without_mem_watermark() {
        let mut b = board(0.2, 0.3, 0.95, 0.2, 0.5);
        group_dynamics(&mut b);
        assert!(b.mem_usage < 0.90, "前提: mem 未过水位");
        assert!(
            b.trigger_cleanup,
            "高 io 应经 X 触发清理（X 独立路径）: glia_x={}",
            b.glia_x
        );
    }

    // 契约：X 未达阈值时，mem 水位路可独立点亮清理（双路解耦）。
    #[test]
    fn cleanup_triggers_on_mem_watermark_alone() {
        let mut b = board(0.2, 0.95, 0.0, 0.2, 0.5);
        group_dynamics(&mut b);
        assert!(b.trigger_cleanup, "mem 过水位应触发: glia_x={}", b.glia_x);
        assert!(
            b.glia_x <= 100.0,
            "此例 X 未达阈值，证明走的是 mem 路: glia_x={}",
            b.glia_x
        );
    }

    // 契约：常规负载下两路都不触发，避免误回收。
    #[test]
    fn no_cleanup_under_normal_load() {
        let mut b = board(0.1, 0.4, 0.1, 0.1, 0.5);
        group_dynamics(&mut b);
        assert!(!b.trigger_cleanup, "低负载不应触发清理");
    }

    // ===== io 采集解析（纯函数） =====

    // 契约：iowait 增量 / 总增量即 io 占比（30/100 ⇒ 0.30）。
    #[test]
    fn io_usage_parses_iowait_delta() {
        let prev = parse_cpu_times("cpu  100 0 100 700 100 0 0 0 0 0\n").unwrap();
        let cur = parse_cpu_times("cpu  120 0 110 740 130 0 0 0 0 0\n").unwrap();
        // total 增量 = 1100-1000 = 100；iowait 增量 = 130-100 = 30 ⇒ 0.30
        let io = io_usage_from_delta(prev, cur);
        assert!((io - 0.30).abs() < 1e-4, "io={}", io);
    }

    // 契约：两次快照相同（无时间推进）时返回 0，不产生 NaN。
    #[test]
    fn io_usage_zero_when_no_elapsed() {
        let t = parse_cpu_times("cpu  100 0 100 700 100 0 0 0 0 0\n").unwrap();
        assert_eq!(io_usage_from_delta(t, t), 0.0);
    }
}
