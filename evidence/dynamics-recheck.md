# 动力学方程复核与修复记录（本轮）

© 2026 紫枢联合组织 · AGPL-3.0-only

范围：仅 `core/src/main.rs` 的 `group_dynamics` 与其单测。未动 native/、config/、引导层、README/CHANGELOG 叙述、版本值。

## 1. 七条线索复核

| # | 结论 | 位置 | 复算式 |
|---|---|---|---|
| 1 | 五式为代数/闭式函数，无积分微分求解；注释自称「微积分方程」 | `core/src/main.rs` group_dynamics | `λ·e^{-0.05dt}` 为解析因子乘旧值，无 Euler/RK 步进 |
| 2 | 采集漏写 `io_usage`；`cpu_temp` 只进日志 | 采集线程 | 写 dt/cpu/mem/load/cpu_temp，无 io；group_dynamics 无 temp 引用 |
| 3 | `raw_pi` 恒 < 1，Π 恒 1 | group_dynamics | `K≤0.92`、`β(1-α)≤1` ⇒ 乘积≤0.92；`λ≥0`（实际≥49）⇒ raw≤0.92<1 |
| 4 | Π 恒 1 ⇒ I 只随 dt | group_dynamics | `I=1·e^{-0.05dt}·ln(1/dt+1)` |
| 5 | σ 项恒被截；X≤36；`>100` 永不成立；触发只靠 mem | group_dynamics | `σ=dt·cpu≤0.25` ⇒ `σ-5<0`；`x_base≤6` ⇒ `X≤36` |
| 6 | 旧单测同公式自证；eq5 的 trigger 实为 mem 路 | tests | eq5 `mem=0.95`⇒`X=(15.2-10)²=27.04<100`，trigger 来自 `mem>0.90` |
| 7 | align_test 只回显；内嵌 glia_x=121 超运行上限 | `native/tests/align_test.c` | 不调用方程；上限 36，121>36；`align_expected.txt` 的 k_val=12.35 亦只是回显 |

## 2. 值域对账（修复前 / 修复后）

四组代表点：空闲、中载、满载高温、io 高压。

| 点 | 指标 | 修复前 | 修复后 |
|---|---|---|---|
| 空闲 | K / λ / Π / I / X / trig | 0.160 / 0.98 / **1.000** / 1.071 / 0.00 / F | 0.160 / 0.98 / **8.239** / 8.828 / 0.00 / F |
| 中载 | 同上 | 0.520 / 49.38 / **1.000** / 1.589 / 0.00 / F | 0.520 / 49.38 / **2.415** / 3.839 / 0.00 / F |
| 满载高温 | 同上 | 0.880 / 96.78 / **1.000** / 1.071 / 27.04 / T(mem) | 0.880 / 100.0 / **0.400** / 0.429 / 246.49 / T |
| io 高压 | 同上 | 0.450 / 12.75 / **1.000** / 1.071 / 0.00 / **F** | 0.450 / 12.75 / **4.382** / 4.696 / 110.25 / **T(X 路)** |

要点：
- 修复前 Π 恒 1、I 在固定 dt 下恒 1.071（只随 dt）、X 上限 27.04、io 高压不触发。
- 修复后 Π 在 [0.4, 8.24] 区间有区分度，I 随负载变，X 可达 246（值域内），io 高压由 X 路独立触发。

## 3. 新增测试（性质断言，先红后绿）

| 测试 | 修复前 | 修复后 |
|---|---|---|
| k_responds_to_each_input | 绿 | 绿 |
| lambda_rises_with_cpu_overload | 绿 | 绿 |
| lambda_rises_with_io_overload | 绿 | 绿 |
| lambda_rises_with_temperature | **红** | 绿 |
| pi_varies_with_load_and_drops_under_stress | **红** | 绿 |
| memory_i_varies_with_load_at_fixed_dt | **红** | 绿 |
| glia_x_responds_to_io_not_constant | **红** | 绿 |
| cleanup_triggers_on_io_stress_without_mem_watermark | **红** | 绿 |
| cleanup_triggers_on_mem_watermark_alone | 绿 | 绿 |
| no_cleanup_under_normal_load | 绿 | 绿 |
| sanitize_handles_non_finite_and_clamps | 绿 | 绿 |
| io_usage_parses_iowait_delta | —（新增） | 绿 |
| io_usage_zero_when_no_elapsed | —（新增） | 绿 |

修复前红灯 5 项，修复后 13/13 全绿。

## 4. 常量（均附量纲/推导/值域）

见 `core/src/main.rs` 顶部常量块：K_IDLE_BASELINE/K_TERM_COUNT、LAMBDA_DECAY/PAIN_*、TEMP_COMFORT_C/TEMP_PAIN_SPAN、PI_BASE/PI_LAMBDA_REF/PI_FLOOR、X_MEM_GB/X_IO_GAIN、X_TRIGGER/MEM_WATERMARK 等。

## 5. 未覆盖项

- 仍为动力学递推，非严格微积分/ODE 数值解。
- README 叙事差异未裁定。
- io 依赖 Linux `/proc/stat`。
- align_test 仍只是 ABI 回显。
