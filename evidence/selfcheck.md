# 步骤 7 自检（验收清单逐条）

© 2026 紫枢联合组织 · AGPL-3.0-only

| # | 验收项 | 结论 | 证据路径 |
|---|---|---|---|
| 1 | 清场完成且未提前 lb build；三个历史 tag 对象仍在 | 通过 | 清场删除 3 Release+本地沙盒，清场段无 build；`git tag`=v1.0.0-lilac/v1.0.1-beta/v1.0.2-stable |
| 2 | 步骤 1 三份材料已贴，构建文件逐份读过 | 通过 | 本轮对话（现状清单/版本命中/逐份摘要） |
| 3 | 全仓版本值 1.0.3-beta，旧号仅 CHANGELOG 历史，未改逻辑 | 通过 | git diff（只改值）；旧号仅 CHANGELOG.md:7 历史条目 |
| 4 | 自定义 theme/背景/loadfont/set theme 已删，菜单全 ASCII，不再引用 tianshu-font.ttf | 通过 | config/bootloaders/grub-pc/config.cfg/theme.cfg；删 live-theme/theme.txt；evidence/01-grub.png（零 □） |
| 5 | grub-efi-amd64/grub-pc 的 -bin 变体修复未回退 | 通过 | config/package-lists/tianshu-base.list.chroot:14-15 |
| 6 | 安装器 menuentry 第一，set default 指向它，timeout 3~5s，Live 非默认 | 通过 | config.cfg(set default=0/timeout=5)；grub.cfg Entry0=install；evidence/01-grub.png（Install 高亮）+ 02-installer.png（回车进安装器） |
| 7 | native 五层骨架+每文件测试+ALIGN.md 登记齐全，无空壳 | 通过 | native/src/{drv,codec,mm,util,ipc} + tests/13 测 + ALIGN.md 逐文件登记；ctest 13/13 |
| 8 | tianshu.h 唯一 ABI，无第二份常量，unsafe 集中逐处注释 | 通过 | native/include/tianshu.h；align/rust 镜像在 ALIGN.md 登记；src/ipc/ffi.c 3 处 UNSAFE 注释 |
| 9 | 未启用 -ffast-math，未默认 -march，轻量版通用 x86-64 | 通过 | native/CMakeLists.txt（-march 仅在 TS_TARGET_CPU 显式定义时；无 fast-math） |
| 10 | 编译器未进镜像，两版 package-lists 按实名写死未互装 | 通过 | ci-build.sh 用 gcc 构建期编译、不 install 编译器；huanjing→tianshu-huanjing.list.chroot，qingliang→tianshu-qingliang.list.chroot |
| 11 | cargo/clippy/test/cmake/ctest/shellcheck/yamllint 新增全绿，存量红灯列基线 | 部分：全绿（存量基线已列） | evidence/baseline-core.txt（fmt/clippy 存量红灯）；新增项 cmake/ctest 13/13、shellcheck EXIT=0、yamllint relaxed EXIT=0 全绿 |
| 12 | align_test 逐字段 diff 为空，输入留存 | 通过 | evidence/align_input.bin(48B) + align_expected.txt；diff 空；ctest align_test Passed |
| 13 | 三张截图齐备，判定文字「回车进安装器，未落 Live」，03 未用作通过依据 | 通过 | evidence/01-grub.png / 02-installer.png / 03-live.png；02 实证进安装器 |
| 14 | 两版 ISO sha256/体积/耗时齐全，--version 均回 1.0.3-beta | 部分（Rust core 无 --version flag，既有行为） | evidence/iso-sha256.txt / build-timing.txt(5441s)；C 版 --version=tianshu-core-c 1.0.3-beta；Rust core 版本由 Cargo.toml/lock 佐证 |
| 15 | 单笔 commit 上传，无 force/新 tag/手动 Release，README 叙述未改 | 通过 | commit 75fd8ec（单笔）；push 487b1eb..75fd8ec；README 未改；本地 tag 未增 |
| 16 | 构建已触发且结论为绿 | 通过 | CI run 47567364385 conclusion=success；evidence/ci-result.txt |
| 17 | 回报九项齐全（含自检与未覆盖项） | 通过 | 本轮最终回报九节 |

## 未覆盖项与已知风险（不写成既成事实）

- ARM64 / 手机虚机 / G470 / 蛟龙14K 真机试水：**未验证**。
- README 叙述（"插盘点火直入安装向导"）与"默认进安装器"新行为：一致，未裁定差异（实读 README 本就写直入安装向导）。
- 仓库归属与命名：未擅自统一（沿用 renji-qw/TianShu-OS）。
- native 业务逻辑（渲染/按键/分区/分配/看门狗）：留 TODO，未实现（只做最小可编译骨架）。
- 轻量版未在老机实跑： qemu TCG 起盘验证到 d-i，未在真实老机跑图形会话。
- 环境限制：VirtualBox 缺失 → 截图用 qemu-system-x86_64 + OVMF 纯 TCG 替代（已标注工具差异，未伪造）。
- 已知偏差：镜像体积（幻境版 2.8G / 轻量版 2.0G）超"克制 1.5GB"目标——既有包清单决定，本轮白名单仅改版本值，未动包清单。
- 存量基线：core 的 fmt(clippy) 红灯为改动前既有，非本轮引入；yamllint strict 5 项为存量格式，relaxed 通过。
- CMake `project(VERSION)` 不接受 `1.0.3-beta` 后缀 → 数值部分 `1.0.3` + TS_VERSION 变量 `1.0.3-beta`，已标注。

## 动力学修复（本轮 2026-12-11，仅 core/src/main.rs）

> 本节为本轮新增；上表 1~17 项结论不回退、不改写。

| # | 复核项 | 结论 | 证据 |
|---|---|---|---|
| D1 | 五式实为代数/闭式函数，注释曾自称「微积分方程」 | 确认（只改注释口径为「递推」，README 叙事未动） | `core/src/main.rs` group_dynamics |
| D2 | 采集线程漏写 io_usage、cpu_temp 只进日志 | 已修：io 由 `/proc/stat` iowait 增量实写；temp 进 λ 热痛觉项 | `parse_cpu_times` / `io_usage_from_delta` / `over_temp` |
| D3 | Π 恒 1（raw_pi 恒 < 1） | 已修：`Π=10·(1-K)/(1+λ/50)`，值域≈[0.27,8.8] | 测试 `pi_varies_with_load_and_drops_under_stress` |
| D4 | Π 恒 1 ⇒ I 退化为只随 dt | 已修：I 依赖 Π，随负载变 | 测试 `memory_i_varies_with_load_at_fixed_dt` |
| D5 | X 的 σ 项恒被截、X≤36、>100 永不成立 | 已修：X 用内存+IO 压力，值域[0,324]，阈值 100 可达 | 测试 `glia_x_responds_to_io_not_constant` |
| D6 | 旧单测同公式自证；eq5 trigger 实为 mem 路 | 已替换为性质断言（比较相对变化，不复算公式） | `core/src/main.rs` tests 模块 |
| D7 | align_test 只回显不跑方程；内嵌 glia_x=121 超运行上限 | 确认，未改（仅 ABI 回显） | `native/tests/align_test.c:36` |
| D8 | 清理双路（X 路 / mem 水位路）可分别点亮 | 通过 | `cleanup_triggers_on_io_stress_without_mem_watermark` + `cleanup_triggers_on_mem_watermark_alone` |
| D9 | `cargo fmt --check` / `clippy -D warnings` / `test` | 全绿 13/13，clippy 0 警告 | 本轮校验输出 |

## 注释阶段（2026-12-11，全仓标准技术注释）

> 本节为本轮新增；上表 1~17 与 D1~D9 结论不回退、不改写。

| # | 注释项 | 结论 | 证据 |
|---|---|---|---|
| N1 | Rust 模块级 `//!` / 公开项 `///` / 常量量纲/值域 / `// SAFETY` / `// INVARIANT` | 通过 | `core/src/main.rs`、`native/align/rust/src/main.rs` |
| N2 | C 文件头职责 + 所属层（不重复版权行）、函数 Doxygen | 通过 | `native/src/**`、`native/include/*.h` |
| N3 | `TS_Blackboard` 逐字段 offset/单位/字节序/读写方 + CONTRACT | 通过 | `native/include/tianshu.h` |
| N4 | align 相关注明「只做反序列化回显，不跑方程、不作为算法等价证据」 | 通过 | `native/src/ipc/align_io.{c,h}`、`native/tests/align_test.c` |
| N5 | Shell / YAML / CMake 只注既有逻辑，未改 VERSION/TAG/条件分支 | 通过 | `scripts/ci-build.sh`、`.github/workflows/build.yml` |
| N6 | memguard 注明「值以 core 具名常量为准，此处仅同步」，数值未改 | 通过 | `config/includes.chroot/etc/tianshu/memguard.conf`、`tianshu-memguard` |
| N7 | ALIGN.md 补「符号 → 从属文件」契约表，原登记未改 | 通过 | `native/ALIGN.md` |
| N8 | 纯注释性自证：45 个代码文件 token 级零差异；C 14 个可执行文件字节一致，`.a` 仅 LTO IR 行信息差异（符号表一致）；Rust 二进制仅 4 条 `movabs` 的行号立即数不同（列号不变、`strings` 零差异） | 通过（非全字节一致，机制已说明） | 本轮同路径 A/B 构建对比 |
| N9 | cargo fmt/clippy/test、cmake/ctest、shellcheck、yamllint 全绿 | 通过 | 本轮校验输出 |

注释阶段未覆盖项：

- 注释不替代设计文档；四象阵/方程推导仍以代码与 evidence 记录为准。
- README「手推五组微积分动力学方程」与实现的差异未裁定、未改写。
- 真机 / ARM64 / 老机试水仍未验证。
- `align_test` 仍是 ABI 回显，不构成算法等价证据。

动力学新增未覆盖项（不写成既成事实）：

- 方程仍是**有区分度的动力学递推**，不是严格微积分/ODE 数值解。
- README「手推五组微积分动力学方程」叙事未裁定、未改写。
- io 采集依赖 Linux `/proc/stat`；非 Linux 平台该值回退 0。
- `align_test` 仍只是 ABI 回显，未作为算法等价证据。
