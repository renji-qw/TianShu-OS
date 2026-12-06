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
