# TianShu OS — native C 侧分层骨架

© 2026 紫枢联合组织 (Zishu Alliance) · AGPL-3.0-only

本次新建的 C 侧外围骨架，与 Rust core（`core/src/main.rs`）按 ABI 对齐。
**五组方程、中宫黑板语义与动力学常量仍在 Rust core**，本目录不重写算法，
只做 drv / codec / mm / util / ipc 五层外围与对齐验证。

- 唯一 ABI：`include/tianshu.h`；常量唯一来源：`include/tianshu_const.h`
- 对齐依据与逐文件登记：见 [ALIGN.md](ALIGN.md)
- 编译：`cmake -B build -S native && cmake --build build && ctest --test-dir build`
- 对齐校验：`align_test` 读 `evidence/align_input.bin`，与 Rust 端逐字段 diff（容差 1e-6）

`build/` 为临时目录，不入库；编译器只在构建期出现，不进入任何最终 ISO 镜像。
