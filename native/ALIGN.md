# native/ 与 Rust core 对齐登记（ALIGN.md）

© 2026 紫枢联合组织 (Zishu Alliance) · AGPL-3.0-only

## 边界（不可越）

- **五组方程、中宫黑板语义、动力学常量（K_FLOOR/K_CEIL/LAMBDA_INIT 及权重）一律留 Rust core**（`core/src/main.rs`）。C 侧不得改方程、改常量、改输出语义。
- **唯一 ABI 来源**：`include/tianshu.h`（结构体/枚举/字节序只此一份）。`include/tianshu_const.h` 为 C 侧外围常量唯一来源。
- **Rust 侧绑定**：本仓构建期无 bindgen，`native/align/rust/src/main.rs` 的 `#[repr(C)] TsBlackboard` 由 `tianshu.h` 的 `TS_Blackboard` **一次性生成并在此登记**；禁止在别处手抄第二份常量或结构体字段。若 tianshu.h 变更，须同步重新生成本镜像并更新本登记。
- **FFI**：所有跨语言边界集中在 `src/ipc/ffi.c`，每处 unsafe/边界均有原因注释；热路径一次调用交一批（`TS_EventBatch`），禁止一个点一次。
- 编译：`-O2 -flto`，C11；**不默认启用 `-march`**（仅显式 `TS_TARGET_CPU` 才开）；**禁 `-ffast-math`** 及任何改浮点语义的开关；禁混淆；轻量版基线保持通用 x86-64。编译器只在构建期出现，不进任何最终镜像；`build/` 不入库。

## 对齐判定依据

`align_test` 与 Rust 端 `align_dump` 读同一份 `evidence/align_input.bin`（48 字节：11×f32 + 1×u8 + 3 pad，小端），逐字段回显比对，**容差 1e-6**，diff 为空才通过。输入文件留存于 `evidence/align_input.bin`，Rust 期望回显留存于 `evidence/align_expected.txt`。

## 每文件登记（一行一项）

| 文件 | 行数职责 | 测试 |
|---|---|---|
| `include/tianshu.h` | 唯一 ABI：TS_Blackboard(12 字段/48B)/枚举/字节序/版本串 | `align_test`（布局） |
| `include/tianshu_const.h` | C 侧外围常量唯一来源（环/日志/池/水位/容差） | 各测试引用 |
| `src/drv/framebuffer.c/.h` | 帧缓冲节点探测；渲染留 TODO | `test_framebuffer` |
| `src/drv/input.c/.h` | 输入(evdev)节点探测；按键映射留 TODO | `test_input` |
| `src/drv/block.c/.h` | 块设备节点探测；分区/快照留 TODO | `test_block` |
| `src/codec/raster.c/.h` | 栅格/字体文本宽度（ASCII 基线）；字形渲染留 TODO | `test_raster` |
| `src/codec/config.c/.h` | 配置 ENABLED=0/1 解析；更多键留 TODO | `test_config` |
| `src/mm/pool.c/.h` | 静态内存池预分配；分配策略留 TODO | `test_pool` |
| `src/mm/reclaim.c/.h` | 1G 内存回收水位判定；实际 MADV 在 Rust core | `test_reclaim` |
| `src/util/ring.c/.h` | SPSC 环缓冲骨架 | `test_ring` |
| `src/util/atomic.c/.h` | C11 原子计数骨架 | `test_atomic` |
| `src/util/time.c/.h` | 单调时钟源（ms） | `test_time` |
| `src/util/log.c/.h` | 覆盖写日志环 | `test_log` |
| `src/ipc/ffi.c/.h` | FFI 桥：ABI 转换，unsafe 集中 3 处逐处注释 | `test_ffi` |
| `src/ipc/align_io.c/.h` | align 工具读 bin/逐字段回显（非算法） | `align_test` |
| `src/align_dump.c` | C 侧回显入口 | `align_test` |
| `align/rust/src/main.rs` | Rust 侧 ABI 镜像回显（由 tianshu.h 生成，登记于此） | 外部 diff |
| `tests/*.c` | 每模块一测 + align_test | — |

## 符号 → 从属文件（契约）

| 符号 | 唯一定义处 | 允许引用方 | 约束 |
|---|---|---|---|
| `TS_Blackboard` | `include/tianshu.h` | `native/src/**`、`align/rust/src/main.rs` | 字段序/宽度/偏移不可单侧改；改则同步 `evidence/align_input.bin` 与 `align_expected.txt` |
| `TIANSHU_ABI_VERSION` | `include/tianshu.h` | `src/tianshu_core_c.c`、`CMakeLists.txt` | 与 `Cargo.toml`、CMake `TS_VERSION` 同值 |
| `TS_RING_CAPACITY_DEFAULT` | `include/tianshu_const.h` | `src/util/ring.c` | 仅 C 侧外围；不映射为动力学常量 |
| `TS_LOG_RING_BYTES` | `include/tianshu_const.h` | `src/util/log.c` | 同上 |
| `TS_POOL_CHUNK_BYTES` | `include/tianshu_const.h` | `src/mm/pool.c` | 同上 |
| `TS_RECLAIM_WATERMARK_MIB` | `include/tianshu_const.h` | `src/mm/reclaim.c` | 判定骨架；真正回收在 Rust core |
| `TS_ALIGN_EPSILON` | `include/tianshu_const.h` | `tests/align_test.c` | float 绝对容差，仅比对用 |
| K/λ/Π/I/X 常量 | `core/src/main.rs` | 无（C 侧不得引用） | C 侧只做 ABI 回显，禁止重写方程 |

## 未实现（TODO，禁止写成既成事实）

- 各模块业务逻辑（渲染、按键映射、分区/快照、分配策略、看门狗判定）均为最小可编译骨架，留 TODO，由后续指令确定。
- 五组方程与黑板语义不在 C 侧实现，继续由 Rust core 承担。
