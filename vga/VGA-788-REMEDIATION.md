# vga=788 根治报告（天枢恒 OS / 分支 polish/violet-motion）

目标：制品 ISO 中 Legacy BIOS 与 UEFI（含 failsafe / 兼容模式）的引导配置 `grep -r "vga="` **零命中**，QEMU 两种固件均能正常进菜单与桌面。

## 第一层：源头（lb config / 仓库）

| 命中 | 说明 | 处理 |
|---|---|---|
| `/usr/lib/live/build/config` L364-367 | `lb config --bootappend-live-failsafe` 可覆盖默认 failsafe 参数 | `scripts/ci-build.sh` 显式传 `--bootappend-live-failsafe "boot=live components memtest noapic noapm nodma nomce nosmp nosplash"`（无 vga=） |
| `/usr/lib/live/build/configuration.sh` L406 | `LB_BOOTAPPEND_LIVE_FAILSAFE` 默认值含 `vga=788` | 同上，构建期覆盖；仓库 `lb config` 调用处已核对，`--bootappend-live` / `--bootappend-install` 均不带 vga= |
| `scripts/ci-build.sh`（旧） | 未覆盖 failsafe，导致默认值注入模板 | 本轮已补参数，见上 |
| 仓库 `config/bootloaders/**` | 本轮新增模板，无 `vga=` 字面量（仅注释出现「无 vga=」） | 保留注释，实际 append 无该键 |

## 第二层：live-build 模板层（构建期覆盖）

| 命中 | 说明 | 处理 |
|---|---|---|
| `/usr/lib/live/build/binary_grub_cfg` L227 `APPEND_DI="vga=normal ${LB_BOOTAPPEND_INSTALL} --- quiet"` | GRUB 文本安装项 | 仓库 `config/bootloaders/grub-pc/grub.cfg` 不引用 `@APPEND_DI@`，直接用 `@LB_BOOTAPPEND_INSTALL@`（无 vga=） |
| `/usr/lib/live/build/binary_grub_cfg` L231 `APPEND_GI="vga=788 ${LB_BOOTAPPEND_INSTALL} --- quiet"` | GRUB 图形安装项 | 同上；`config/bootloaders/grub-pc/install*.cfg` 已逐字去掉 vga=788 |
| `/usr/share/live/build/bootloaders/grub-pc/install_gui.cfg` / `install_text.cfg` / `install_start_*.cfg` | 官方模板自带 `vga=788` | `config/bootloaders/grub-pc/` 同名覆盖（已去键）；`lb config` 后由 `ci-build.sh` 铺入 `$LIVE/config/bootloaders` |
| `LB_BOOTAPPEND_LIVE_FAILSAFE` 默认值 | 注入 failsafe 与 isolinux failsafe | 第一层显式覆盖 + 模板 `@APPEND_LIVE_FAILSAFE@` 替换后无 vga= |
| UEFI GRUB | 官方模板可能写死 gfxmode/vga | `config/bootloaders/grub-pc/config.cfg` 使用 `gfxpayload=keep` + `gfxmode=1024x768,800x600,auto`，不写 vga= |
| syslinux/isolinux | 官方 `install_gui.cfg` / `stdmenu.cfg` 带 vga 与 Debian 螺旋 | `config/bootloaders/syslinux_common/` 与 `config/bootloaders/isolinux/` 覆盖，菜单背景换成 `grub/isolinux-splash-640x480.png` |

兜底闸门：`config/hooks/normal/0200-tianshu-grub.binary` 在 `binary_grub_cfg` / `binary_syslinux` 之后遍历所有 `*.cfg` 删除残留 `vga=` 并按零命中断言，同时校验菜单顺序、默认项、超时与主题。

## 第三层：产品（ISO 实证）

CI 中 `scripts/ci-build.sh` 的 `verify_iso_boot()` 从 ISO 提取 `/isolinux` 与 `/boot/grub`（UEFI 的 `efi.img` 若内嵌 `grub.cfg` 也检查），断言：

- `grep -RIn --include='*.cfg' 'vga='` → 零命中；
- GRUB 顶层顺序：Graphical install / Install (text mode) / Safe Graphics / Boot from first hard disk，Advanced options 在第 4 项；
- isolinux：graphical-install（menu default）/ text-install / safe-graphics / advanced / first-hdd，`timeout 50`（5s）；
- `boot/grub/themes/tianshu/theme.txt` 与 `isolinux/splash.png` 存在。

> 构建/验收记录（CI 完成后填充）：Action run 链接、耗时、ISO sha256/体积、Legacy/UEFI QEMU 截图路径。

## 验收状态

- 源码层：已修（failsafe 显式覆盖 + 模板覆盖）。
- 模板层：已修（仓库覆盖 + binary hook 断言）。
- 产品层：待 CI 产物与 QEMU 双固件实测后在本文件回填。
