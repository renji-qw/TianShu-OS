#!/usr/bin/env bash
# SPDX-License-Identifier: AGPL-3.0-only
# Copyright (C) 2026 紫枢联合组织 / TianShu OS Project
#
# 天枢 OS —— 构建脚本（Debian stable/trixie + live-build，全白牌）
#
#   容器：debian:trixie
#   流程：lb config → 放 package-lists / hooks / 白牌资源 → lb build
#   产出：out/tianshu-<edition>-<ver>.iso.xz（幻境版先出，轻量版随后）
#
# 与旧版（CachyOS/archiso）的差别：
#   * 不再有 pacman / SigLevel / mirrorlist / archiso / mkinitcpio / clone CachyOS-Live-ISO
#   * 不再有改 util-iso.sh、util.sh、profiledef.sh 的 python 脏活
#   * core 一律 rustup + RsProxy 编 x86_64-unknown-linux-musl 静态产物，不用 apt 的 rustc
set -euo pipefail

R="$(cd "${WORKSPACE:-/work}" && pwd)"
OUT="$R/out"
LIVE="$R/.live"          # live-build 工作区（临时，不入库）
STAGE="$R/.stage"        # 脚本生成的白牌资源（临时，不入库）
VER="1.0.3-beta"
CORE=""

log(){ printf '==> %s\n' "$*"; }
warn(){ printf '!! %s\n' "$*" >&2; }
die(){ printf '!! %s\n' "$*" >&2; exit 1; }

export TZ=UTC USER="${USER:-root}"
export DEBIAN_FRONTEND=noninteractive
cd "$R"

# ---------------------------------------------------------------- 0 自检
log "0 环境自检"
for f in configs/tianshu.service \
         config/package-lists/tianshu-base.list.chroot \
         config/package-lists/tianshu-huanjing.list.chroot \
         config/package-lists/tianshu-qingliang.list.chroot \
         config/hooks/normal/0100-tianshu.chroot \
         config/hooks/normal/0200-tianshu-grub.binary; do
    [ -f "$f" ] || die "缺 $f"
done
[ -d configs/kde ] || die "缺 configs/kde"
for f in logo/tianshu-heng-outlined.svg logo/tianshu-heng-transparent-dark.svg \
         grub/theme/theme.txt grub/theme/background.png grub/isolinux-splash-640x480.png \
         plymouth/themes/tianshu/tianshu.plymouth plymouth/themes/tianshu/tianshu.script \
         plymouth/themes/tianshu-reduced/tianshu-reduced.plymouth \
         plymouth/themes/tianshu-reduced/tianshu-reduced.script \
         wallpapers/png/tianshu-dawn-1920x1080.png wallpapers/png/tianshu-login-blur-1920x1080.png \
         wallpapers/png/tianshu-solid-violet-1920x1080.png \
         sddm/assets/logo-dark-512.png sddm/assets/avatar-mark-128.png; do
    [ -f "$f" ] || die "缺视觉资源 $f"
done

# ---------------------------------------------------------------- 1 依赖（apt 源走 USTC）
log "1 依赖（apt 源 → USTC）"
# 注：海外跑机到 USTC 的 TLS 链路常被干扰（证书校验失败），apt 仓完整性由
# InRelease 的 GPG 签名保证，故源走 http；USTC 取不到索引时回落 deb.debian.org。
set_apt_sources() { # $1=debian 源  $2=security 源
    local f
    for f in /etc/apt/sources.list /etc/apt/sources.list.d/*.list /etc/apt/sources.list.d/*.sources; do
        [ -f "$f" ] || continue
        sed -i -E \
            -e "s|https?://deb\\.debian\\.org/debian-security|$2|g" \
            -e "s|https?://security\\.debian\\.org/debian-security|$2|g" \
            -e "s|https?://mirrors\\.ustc\\.edu\\.cn/debian-security|$2|g" \
            -e "s|https?://deb\\.debian\\.org/debian|$1|g" \
            -e "s|https?://security\\.debian\\.org/debian|$1|g" \
            -e "s|https?://mirrors\\.ustc\\.edu\\.cn/debian|$1|g" "$f"
    done
}
MIRROR="http://mirrors.ustc.edu.cn/debian"
MIRROR_SEC="http://mirrors.ustc.edu.cn/debian-security"
set_apt_sources "$MIRROR" "$MIRROR_SEC"
apt-get update -qq || true
if ! apt-cache show live-build >/dev/null 2>&1; then
    warn "USTC 源取不到索引，回落 deb.debian.org"
    MIRROR="https://deb.debian.org/debian"
    MIRROR_SEC="https://deb.debian.org/debian-security"
    set_apt_sources "$MIRROR" "$MIRROR_SEC"
    apt-get update -qq || die "apt 源均不可用"
fi
# live-build + 构建工具链 + 开机动画 + logo 生成（PIL/CJK 字体）
# desktop-base：官方壁纸主题（ceratopsian）与 Debian 螺旋素材的实际安装路径以此为准。
# 说明：apt 的 rustc 一概不用，core 走 rustup。
# libc6-dev 必须显式装：trixie 的 gcc 不硬依赖它，而宿主 build script 链接
# 需要它提供的 crt 对象（Scrt1.o/crti.o/crtn.o）与 libc.so 桩。
apt-get install -y --no-install-recommends \
    live-build debootstrap squashfs-tools xorriso grub2-common grub-efi-amd64-bin \
    mtools dosfstools plymouth plymouth-themes desktop-base \
    python3 python3-pil python3-fonttools fonts-noto-cjk \
    gcc libc6-dev musl-tools ca-certificates curl xz-utils file

# ---------------------------------------------------------------- 2 core（rustup + RsProxy）
log "2 core（rustup + RsProxy → x86_64-unknown-linux-musl）"
export RUSTUP_DIST_SERVER="https://rsproxy.cn"
export RUSTUP_UPDATE_ROOT="https://rsproxy.cn/rustup"
if ! command -v rustup >/dev/null 2>&1 && [ ! -x /root/.cargo/bin/rustup ]; then
    curl --proto '=https' --tlsv1.2 -sSf https://rsproxy.cn/rustup-init.sh -o /tmp/rustup-init.sh \
        || curl -sSf https://sh.rustup.rs -o /tmp/rustup-init.sh
    # 只装 rustup 本体；工具链交给下面带回落的 install_toolchain，
    # 避免 init 阶段 RsProxy 被跨境链路重置时整个构建暴毙
    sh /tmp/rustup-init.sh -y --no-modify-path --profile minimal --default-toolchain none
fi
export PATH="/root/.cargo/bin:${PATH}"
install_toolchain() {
    rustup default stable && rustup target add x86_64-unknown-linux-musl
}
# RsProxy 跨境链路可能被 TLS 干扰/连接重置：先重试，仍不行回落官方源（仍走 rustup，不用 apt 的 rustc）
ok=0
for try in 1 2 3; do
    if install_toolchain; then ok=1; break; fi
    warn "rustup 工具链安装失败（第 ${try} 次）"
    sleep 5
done
if [ "$ok" != 1 ]; then
    warn "RsProxy 不可用，rustup 回落官方源"
    export RUSTUP_DIST_SERVER="https://static.rust-lang.org"
    export RUSTUP_UPDATE_ROOT="https://static.rust-lang.org/rustup"
    install_toolchain || die "rustup 工具链安装失败（官方源也不可用）"
fi
if ! (cd core && RUSTFLAGS="-C target-cpu=x86-64" cargo build --release --target x86_64-unknown-linux-musl); then
    # musl 链接器兜底（部分环境需要显式 musl-gcc）
    (cd core && CARGO_TARGET_X86_64_UNKNOWN_LINUX_MUSL_LINKER=musl-gcc \
        RUSTFLAGS="-C target-cpu=x86-64" cargo build --release --target x86_64-unknown-linux-musl)
fi
CORE="$R/core/target/x86_64-unknown-linux-musl/release/tianshu_core"
[ -x "$CORE" ] || die "缺 $CORE"

# ---- 2b native C 版（轻量版用）：仅构建期编译，编译器不进镜像 ----
log "2b native C 版 tianshu-core-c（gcc -O2 -flto，通用 x86-64，无 march/fast-math）"
CORE_C="$R/core/target/tianshu-core-c"   # core/target/ 已在 .gitignore，构建产物不入库
mkdir -p "$R/core/target"
gcc -O2 -flto -std=c11 -Wall -Wextra \
    -I"$R/native/include" \
    "$R/native/src/tianshu_core_c.c" -o "$CORE_C" \
    || die "native C 版编译失败"
[ -x "$CORE_C" ] || die "缺 $CORE_C"

# ---------------------------------------------------------------- 3 组装天枢恒视觉资源
# 素材全部来自仓库（logo/ wallpapers/ grub/ plymouth/ sddm/），构建期只做组装，不联网取图。
# 素材生成脚本（logo/generate_logo.py、wallpapers/generate_assets.py）仅开发期使用，不进镜像。
log "3 组装视觉资源（天枢恒 logo / GRUB / Plymouth / SDDM / 壁纸）"
rm -rf "$STAGE"
mkdir -p "$STAGE"

# 3a Plymouth：完整三段主题 + 低内存/reduce-motion 精简主题
install -d "$STAGE/usr/share/plymouth/themes"
cp -a "$R/plymouth/themes/tianshu" "$STAGE/usr/share/plymouth/themes/"
cp -a "$R/plymouth/themes/tianshu-reduced" "$STAGE/usr/share/plymouth/themes/"

# 3b 壁纸：静态紫罗兰晨光（1920×1080）+ SDDM 预模糊背景 + 源 SVG
install -d "$STAGE/usr/share/backgrounds/tianshu"
install -m644 "$R/wallpapers/png/tianshu-dawn-1920x1080.png" "$STAGE/usr/share/backgrounds/tianshu/"
install -m644 "$R/wallpapers/png/tianshu-login-blur-1920x1080.png" "$STAGE/usr/share/backgrounds/tianshu/"
install -m644 "$R/wallpapers/png/tianshu-solid-violet-1920x1080.png" "$STAGE/usr/share/backgrounds/tianshu/"
install -m644 "$R/wallpapers/tianshu-dawn.svg" "$STAGE/usr/share/backgrounds/tianshu/"
install -d "$STAGE/usr/share/wallpapers/tianshu/contents/images"
ln -sf /usr/share/backgrounds/tianshu/tianshu-dawn-1920x1080.png \
    "$STAGE/usr/share/wallpapers/tianshu/contents/images/tianshu-dawn.png"

# 3c 已安装系统的 GRUB 主题（live ISO 的 /boot/grub/themes 由 includes.binary 注入）
install -d "$STAGE/usr/share/grub/themes/tianshu"
install -m644 "$R/grub/theme/"* "$STAGE/usr/share/grub/themes/tianshu/"

# 3d 图标 / Calamares 品牌页 / 系统信息 logo（深紫 #5A2E7A 透明底）
install -d "$STAGE/usr/share/icons/hicolor/256x256/apps" "$STAGE/usr/share/tianshu"
install -m644 "$R/logo/png/tianshu-heng-mark-mono-256.png" \
    "$STAGE/usr/share/icons/hicolor/256x256/apps/tianshu-logo.png"
install -d "$STAGE/usr/share/calamares/branding/tianshu"
install -m644 "$R/logo/png/tianshu-heng-transparent-dark-512.png" \
    "$STAGE/usr/share/calamares/branding/tianshu/logo.png"
install -m644 "$R/logo/png/tianshu-heng-transparent-dark-512.png" \
    "$STAGE/usr/share/tianshu/tianshu-logo.png"

# 3e 路径清单（供 hook / 审阅对照）
cat > "$STAGE/usr/share/tianshu/wallpaper-paths.conf" <<'PATHS'
WALLPAPER=/usr/share/backgrounds/tianshu/tianshu-dawn-1920x1080.png
LOGIN_BACKGROUND=/usr/share/backgrounds/tianshu/tianshu-login-blur-1920x1080.png
LOCKSCREEN=/usr/share/backgrounds/tianshu/tianshu-dawn-1920x1080.png
WALLPAPER_SOLID=/usr/share/backgrounds/tianshu/tianshu-solid-violet-1920x1080.png
GRUB_THEME=/usr/share/grub/themes/tianshu/theme.txt
PLYMOUTH_THEME=tianshu
PLYMOUTH_REDUCED=tianshu-reduced
PATHS

# 3f 内核早期 fallback：16×16 单色 PPM（无横幅、无碎字）
python3 - "$STAGE/usr/share/tianshu/tianshu-logo.ppm" <<'PPMGEN'
import sys
from PIL import Image, ImageDraw
N = 16
mono = Image.new("L", (N, N), 0)
md = ImageDraw.Draw(mono)
md.rectangle([0, 0, N - 1, N - 1], outline=255)
md.line([4, 8, 11, 8], fill=255)
md.line([8, 4, 8, 11], fill=255)
mp = mono.load()
with open(sys.argv[1], "w", encoding="ascii") as f:
    f.write("P3\n%d %d\n255\n" % (N, N))
    for y in range(N):
        f.write(" ".join("255 255 255" if mp[x, y] >= 128 else "0 0 0" for x in range(N)) + "\n")
PPMGEN
[ -f "$STAGE/usr/share/plymouth/themes/tianshu/tianshu.script" ] || die "Plymouth 主题组装失败"
[ -f "$STAGE/usr/share/grub/themes/tianshu/theme.txt" ] || die "GRUB 主题组装失败"

# ---------------------------------------------------------------- 4 双版构建
# 产物层（第三层）vga= 回归闸门：直接从 ISO 提取引导目录检查，不依赖构建中间态。
verify_iso_boot() {
    local iso="$1" label="$2" chk="$R/.iso-check"
    rm -rf "$chk"
    mkdir -p "$chk"
    xorriso -osirrox on -indev "$iso" -extract /isolinux "$chk/isolinux" >/dev/null 2>&1 \
        || { rm -rf "$chk"; die "$label ISO 提取 /isolinux 失败"; }
    xorriso -osirrox on -indev "$iso" -extract /boot/grub "$chk/boot/grub" >/dev/null 2>&1 \
        || { rm -rf "$chk"; die "$label ISO 提取 /boot/grub 失败"; }
    # UEFI 的 efi.img 若内嵌 grub.cfg 也一并查（当前布局 UEFI 读 ISO 根 /boot/grub/grub.cfg）
    if [ -f "$chk/boot/grub/efi.img" ] \
        && mdir -i "$chk/boot/grub/efi.img" ::/EFI/BOOT 2>/dev/null | grep -qi 'grub\.cfg'; then
        if mtype -i "$chk/boot/grub/efi.img" ::/EFI/BOOT/grub.cfg 2>/dev/null | grep -n 'vga=' >&2; then
            rm -rf "$chk"; die "$label UEFI efi.img 内 grub.cfg 残留 vga="
        fi
    fi
    if grep -RIn --include='*.cfg' 'vga=' "$chk" >&2; then
        rm -rf "$chk"; die "$label ISO 引导配置残留 vga="
    fi
    grep -q 'menuentry "Graphical install"' "$chk/boot/grub/grub.cfg" \
        || { rm -rf "$chk"; die "$label GRUB 缺 Graphical install"; }
    grep -q 'Safe Graphics (compatibility mode)' "$chk/boot/grub/grub.cfg" \
        || { rm -rf "$chk"; die "$label GRUB 缺 Safe Graphics"; }
    grep -q 'Graphical install' "$chk/isolinux/menu.cfg" \
        || { rm -rf "$chk"; die "$label isolinux 缺 Graphical install"; }
    grep -q 'Safe Graphics (compatibility mode)' "$chk/isolinux/menu.cfg" \
        || { rm -rf "$chk"; die "$label isolinux 缺 Safe Graphics"; }
    grep -q 'menu default' "$chk/isolinux/menu.cfg" \
        || { rm -rf "$chk"; die "$label isolinux 缺默认项"; }
    grep -q '^timeout 50' "$chk/isolinux/isolinux.cfg" \
        || { rm -rf "$chk"; die "$label isolinux timeout 非 5s"; }
    [ -f "$chk/boot/grub/themes/tianshu/theme.txt" ] \
        || { rm -rf "$chk"; die "$label 缺 GRUB 主题"; }
    [ -f "$chk/isolinux/splash.png" ] \
        || { rm -rf "$chk"; die "$label 缺 isolinux 背景"; }
    rm -rf "$chk"
    echo "[TianShu] $label ISO 引导校验通过：vga= 0 命中，菜单/主题/默认项齐全"
}

build_edition() {
    local ed="$1" label="$2" listfile="$3"
    # 换源重试：$4/$5 给出替代 mirror；缺省沿用全局 USTC（见下方 lb build 兜底）
    local MIRROR="${4:-$MIRROR}" MIRROR_SEC="${5:-$MIRROR_SEC}"
    # 轻量版不装全量固件：关掉 live-build 的自动固件调度（否则它会把
    # firmware-* 全拉回 chroot，约 843MB，导致镜像超过 1.8G）。
    # 幻境版保留固件调度（其专属清单里的 firmware-linux 元包生效）。
    local FIRMWARE_ARGS=()
    if [ "$ed" = "qingliang" ]; then
        FIRMWARE_ARGS=(--firmware-chroot false --firmware-binary false)
    fi
    log "4 [$label] lb config（源：$MIRROR）"
    cd "$LIVE"
    # 每版从干净工作区重建（--all 同时清 cache），避免上一版 edition 的
    # package-list / 引导模板 / preseed 残留混入本版。
    lb clean --all >/dev/null 2>&1 || true
    rm -rf config
    # 引导模板：live-build 官方模板先铺底，再用仓库 config/bootloaders/ 覆盖：
    #   BIOS 介质 = syslinux/isolinux，UEFI = grub-efi。
    # 三个 append 入口（--bootappend-live / --bootappend-live-failsafe / install）均不带 vga=；
    # live-build 默认 LB_BOOTAPPEND_LIVE_FAILSAFE 自带 vga=788，这里显式覆盖去掉。
    # 不传 --bootappend-install：摘掉 preseed/file 注入，语言/时区交回 d-i 首屏自选。
    # d-i 套件固定 trixie，d-i 镜像单独指向 deb.debian.org，避免镜像站缺 installer。
    lb config \
        --architectures amd64 \
        --distribution trixie \
        --debian-installer-distribution trixie \
        --archive-areas "main contrib non-free non-free-firmware" \
        --binary-images iso-hybrid \
        --bootloaders "grub-efi,syslinux" \
        --debian-installer live \
        --debian-installer-gui true \
        --source false \
        --apt-indices false \
        "${FIRMWARE_ARGS[@]}" \
        --linux-flavours amd64 \
        --iso-application "TianShu Heng OS" \
        --iso-publisher "Zishu Alliance" \
        --iso-volume "TIANSHU_OS" \
        --image-name "tianshu-$ed-$VER" \
        --bootappend-live "boot=live components quiet splash username=tianshu hostname=tianshu locales=zh_CN.UTF-8 timezone=Asia/Shanghai" \
        --bootappend-live-failsafe "boot=live components memtest noapic noapm nodma nomce nosmp nosplash" \
        --mirror-bootstrap "${MIRROR}/" \
        --mirror-chroot "${MIRROR}/" \
        --mirror-chroot-security "${MIRROR_SEC}/" \
        --mirror-binary "${MIRROR}/" \
        --mirror-binary-security "${MIRROR_SEC}/" \
        --mirror-debian-installer "https://deb.debian.org/debian/"

    # 仓库引导模板覆盖（无 vga=，自定义菜单顺序/主题）：lb config 后铺入
    rm -rf config/bootloaders
    cp -a "$R/config/bootloaders" config/bootloaders

    log "4 [$label] 放 package-lists / hooks / 白牌资源"
    mkdir -p config/package-lists config/hooks/normal
    install -Dm644 "$R/config/package-lists/tianshu-base.list.chroot" \
        "config/package-lists/00-tianshu-base.list.chroot"
    install -Dm644 "$R/config/package-lists/$listfile" "config/package-lists/10-$listfile"
    install -Dm755 "$R/config/hooks/normal/0100-tianshu.chroot" \
        "config/hooks/normal/0100-tianshu.chroot"
    install -Dm755 "$R/config/hooks/normal/0200-tianshu-grub.binary" \
        "config/hooks/normal/0200-tianshu-grub.binary"

    # 白牌资源：仓库内 includes.chroot + 脚本生成物
    rm -rf config/includes.chroot
    cp -a "$R/config/includes.chroot" config/includes.chroot
    cp -a "$STAGE/." config/includes.chroot/

    # 三阶紫罗兰视觉：configs/kde 原样投放，一字不改
    install -Dm644 "$R/configs/kde/kdeglobals"            config/includes.chroot/etc/xdg/kdeglobals
    install -Dm644 "$R/configs/kde/kwinrc"                config/includes.chroot/etc/xdg/kwinrc
    install -Dm644 "$R/configs/kde/TianShuPurple.colors"  config/includes.chroot/usr/share/color-schemes/TianShuPurple.colors
    install -Dm644 "$R/configs/kde/sddm.conf"             config/includes.chroot/etc/sddm.conf.d/00-tianshu.conf
    install -Dm644 "$R/configs/kde/sddm/Main.qml"         config/includes.chroot/usr/share/sddm/themes/tianshu/Main.qml
    install -Dm644 "$R/configs/kde/sddm/theme.conf"       config/includes.chroot/usr/share/sddm/themes/tianshu/theme.conf
    install -d config/includes.chroot/usr/share/sddm/themes/tianshu/assets
    install -m644 "$R/sddm/assets/logo-dark-512.png"      config/includes.chroot/usr/share/sddm/themes/tianshu/assets/
    install -m644 "$R/sddm/assets/avatar-mark-128.png"    config/includes.chroot/usr/share/sddm/themes/tianshu/assets/

    # 引导阶段资源（includes.binary）：GRUB 主题 + isolinux 背景
    rm -rf config/includes.binary
    mkdir -p config/includes.binary/boot/grub/themes/tianshu config/includes.binary/isolinux
    cp -a "$R/grub/theme/." config/includes.binary/boot/grub/themes/tianshu/
    install -m644 "$R/grub/isolinux-splash-640x480.png" config/includes.binary/isolinux/splash.png

    # core 与用户态服务
    install -Dm755 "$CORE" config/includes.chroot/usr/bin/tianshu_core
    # 轻量版额外装 C 实现（/usr/local/bin/tianshu-core-c, 0755）；完整版不装。
    if [ "$ed" = "qingliang" ]; then
        install -Dm755 "$CORE_C" config/includes.chroot/usr/local/bin/tianshu-core-c
    fi
    install -Dm644 "$R/configs/tianshu.service" config/includes.chroot/usr/lib/systemd/user/tianshu.service

    # 逐版策略：幻境版不挂 memguard，轻量版默认挂
    case "$ed" in
        huanjing) sed -i 's/^ENABLED=.*/ENABLED=0/' config/includes.chroot/etc/tianshu/memguard.conf ;;
        qingliang) sed -i 's/^ENABLED=.*/ENABLED=1/' config/includes.chroot/etc/tianshu/memguard.conf ;;
    esac

    log "4 [$label] lb build"
    local blog="/tmp/ts-lb-$ed.log"
    if ! lb build >"$blog" 2>&1; then
        # 国内镜像偶发缺包/断链：按 USTC → 清华 TUNA → deb.debian.org 逐级重建一次。
        local NEXT_MIRROR="" NEXT_SEC=""
        case "$MIRROR" in
            http://mirrors.ustc.edu.cn/debian)
                NEXT_MIRROR="https://mirrors.tuna.tsinghua.edu.cn/debian"
                NEXT_SEC="https://mirrors.tuna.tsinghua.edu.cn/debian-security"
                ;;
            https://mirrors.tuna.tsinghua.edu.cn/debian)
                NEXT_MIRROR="https://deb.debian.org/debian"
                NEXT_SEC="https://deb.debian.org/debian-security"
                ;;
        esac
        if [ -n "$NEXT_MIRROR" ]; then
            warn "$label 从 $MIRROR 构建失败，换 $NEXT_MIRROR 重建一次"
            tail -n 15 "$blog" >&2
            build_edition "$ed" "$label" "$listfile" "$NEXT_MIRROR" "$NEXT_SEC"
            return $?
        fi
        printf '!! lb build 失败（%s，已试 USTC/TUNA/deb.debian.org），日志尾部：\n' "$label" >&2
        tail -n 60 "$blog" >&2
        exit 1
    fi
    tail -n 6 "$blog"

    log "4 [$label] 收产物"
    local iso
    # 产物落 live-build 工作区根：tianshu-<ed>-<ver>-amd64.hybrid.iso
    iso="$(find "$LIVE" -maxdepth 1 -type f \( -name '*.iso' -o -name '*.hybrid.iso' \) 2>/dev/null | sort | head -1)"
    [ -n "$iso" ] || die "没有 ISO 产出（$label）"
    verify_iso_boot "$iso" "$label"
    cp -f "$iso" "$OUT/tianshu-$ed-$VER.iso"
    rm -f "$iso"
    # 立刻压缩并删原 ISO：workflow 的切片只匹配 *.iso.xz，同时省下临时空间。
    (cd "$OUT" && xz -q -3 -T2 -- "tianshu-$ed-$VER.iso")
    rm -f "$OUT/tianshu-$ed-$VER.iso"
}

mkdir -p "$OUT" "$LIVE"
# 必须清空 out/：workflow 遍历 out/ 上传，残留旧 ISO 会被一起切片并 clobber 到 Release。
rm -rf "${OUT:?}"/*
# 默认两版全出；本地分层验证可用 TS_EDITIONS="qingliang" 只出单版。
for ed in ${TS_EDITIONS:-huanjing qingliang}; do
    case "$ed" in
        huanjing)  build_edition huanjing  "幻境版" tianshu-huanjing.list.chroot ;;
        qingliang) build_edition qingliang "轻量版" tianshu-qingliang.list.chroot ;;
        *) die "未知版本：$ed" ;;
    esac
done

# ---------------------------------------------------------------- 5 收尾
log "5 产物"
cd "$OUT"
ls -lh
shopt -s nullglob
isos=( *.iso.xz )
((${#isos[@]} > 0)) || die "out/ 里没有产物"
log "完成"
