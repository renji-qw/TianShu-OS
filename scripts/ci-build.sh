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

# ---------------------------------------------------------------- 3 生成天枢标识
# 规则：不自绘壁纸/图标/logo；只用 desktop-base 官方素材做「点缀」，
# 启动界面去大圆、去白边方板、去碎字；小字一律纯 ASCII。
log "3 生成启动资源（官方 Debian 螺旋点缀，无自绘 logo）"
rm -rf "$STAGE"
mkdir -p "$STAGE"
TIANSHU_REPO="$R" python3 - "$STAGE" <<'PY'
import os, sys, shutil
from PIL import Image, ImageDraw

STAGE = sys.argv[1]
REPO  = os.environ.get("TIANSHU_REPO", ".")

V1 = (226, 208, 232)   # #E2D0E8
V2 = (216, 209, 230)   # #D8D1E6
V3 = (206, 197, 219)   # #CEC5DB

DB = "/usr/share/desktop-base"
DEBIAN_LOGO = os.path.join(DB, "debian-logos", "logo-64.png")
CERA = os.path.join(DB, "ceratopsian-theme")
WALL_SVG  = os.path.join(CERA, "wallpaper", "contents", "images", "1920x1080.svg")
LOGIN_SVG = os.path.join(CERA, "login", "background.svg")
LOCK_SVG  = os.path.join(CERA, "lockscreen", "contents", "images", "1920x1080.svg")
GRUB_BG   = os.path.join(CERA, "grub", "grub-16x9.png")

def require(path, what):
    if not os.path.exists(path):
        raise SystemExit("[TianShu] 缺 %s（%s）" % (what, path))
    return path

logo = require(DEBIAN_LOGO, "Debian 螺旋 logo")

def gradient(size, top, bottom):
    w, h = size
    img = Image.new("RGB", (1, h))
    d = ImageDraw.Draw(img)
    for y in range(h):
        t = y / max(h - 1, 1)
        if t < 0.55:
            u = t / 0.55
            c = tuple(int(top[i] + (bottom[i] - top[i]) * u) for i in range(3))
        else:
            u = (t - 0.55) / 0.45
            c = tuple(int(V2[i] + (V3[i] - V2[i]) * u) for i in range(3))
        d.point((0, y), fill=c)
    return img.resize((w, h), Image.BICUBIC)

def paste_spiral(img, margin=28, size=64):
    """右下角一枚小螺旋：官方资源原色原形，不拉伸变形。"""
    sp = Image.open(logo).convert("RGBA")
    if sp.size != (size, size):
        sp = sp.resize((size, size), Image.NEAREST)  # logo-64 原生 64x64，不缩放
    img.paste(sp, (img.width - size - margin, img.height - size - margin), sp)

ply = os.path.join(STAGE, "usr/share/plymouth/themes/tianshu")
cal = os.path.join(STAGE, "usr/share/calamares/branding/tianshu")
bg  = os.path.join(STAGE, "usr/share/backgrounds")
ico = os.path.join(STAGE, "usr/share/icons/hicolor/256x256/apps")
th  = os.path.join(STAGE, "boot/grub/themes/tianshu")
spl = os.path.join(STAGE, "bootloaders")
tsd = os.path.join(STAGE, "usr/share/tianshu")
for p in (ply, cal, bg, ico, th, spl, tsd):
    os.makedirs(p, exist_ok=True)

# ---- GRUB 启动画面：三阶紫罗兰渐变 + 右下角官方螺旋（无大圆、无方板、无碎字）
for w, h, out in ((1024, 768, os.path.join(spl, "splash.png")),):
    img = gradient((w, h), V1, V3)
    paste_spiral(img)
    img.save(out)

# 安装后的系统所用 GRUB 主题背景（同一构图）
img = gradient((1024, 768), V1, V3)
paste_spiral(img)
img.save(os.path.join(th, "tianshu-logo.png"))
shutil.copy(os.path.join(th, "tianshu-logo.png"), os.path.join(bg, "tianshu-logo.png"))
shutil.copy(os.path.join(th, "tianshu-logo.png"), os.path.join(ico, "tianshu-logo.png"))

# GRUB 退默认：不生成 custom theme / theme.txt / desktop-image。
# 菜单走 live-build 默认纯文本（ASCII），避免缺字形方框；tianshu-logo.png
# 仅用于进桌面后的背景与图标，不再作 GRUB 背景。

# Plymouth 角标：同一枚官方螺旋（原色原形）
shutil.copy(logo, os.path.join(ply, "debian-spiral.png"))
# Calamares 品牌页 logo 用同一枚官方螺旋（不自绘 logo）
shutil.copy(logo, os.path.join(cal, "logo.png"))

# 官方壁纸主题路径（写入 includes，由 hook 消费；不覆盖 desktop-base 上游文件）
with open(os.path.join(tsd, "wallpaper-paths.conf"), "w", encoding="ascii") as f:
    f.write("WALLPAPER=%s\n" % WALL_SVG)
    f.write("LOGIN_BACKGROUND=%s\n" % LOGIN_SVG)
    f.write("LOCKSCREEN=%s\n" % LOCK_SVG)
    f.write("GRUB_BACKGROUND=%s\n" % GRUB_BG)

# ---- 进度圆点（UI 元素，非 logo）
def dot(path, color, size=32):
    img = Image.new("RGBA", (size, size), (0, 0, 0, 0))
    d = ImageDraw.Draw(img)
    d.ellipse([4, 4, size - 5, size - 5], fill=color)
    img.save(path)

dot(os.path.join(ply, "progress_dot_on.png"),  (42, 36, 56, 255))
dot(os.path.join(ply, "progress_dot_off.png"), V3 + (255,))

# ---- 内核早期 fallback：16×16 单色 PPM（无横幅、无碎字）
N = 16
mono = Image.new("L", (N, N), 0)
md = ImageDraw.Draw(mono)
md.rectangle([0, 0, N - 1, N - 1], outline=255)
md.line([4, 8, 11, 8], fill=255)
md.line([8, 4, 8, 11], fill=255)
mp = mono.load()
with open(os.path.join(tsd, "tianshu-logo.ppm"), "w", encoding="ascii") as f:
    f.write("P3\n%d %d\n255\n" % (N, N))
    for y in range(N):
        f.write(" ".join("255 255 255" if mp[x, y] >= 128 else "0 0 0" for x in range(N)) + "\n")

print("[TianShu] 启动资源：官方 Debian 螺旋点缀，壁纸走 desktop-base/ceratopsian-theme")
PY
[ -f "$STAGE/bootloaders/splash.png" ] || die "启动画面生成失败"

# ---------------------------------------------------------------- 4 双版构建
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
    # 引导退回 live-build 官方模板（/usr/share/live/build/bootloaders）：
    #   BIOS 介质 = syslinux/isolinux，UEFI = grub-efi；不提供 config/bootloaders 覆盖。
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
        --iso-application "TianShu OS" \
        --iso-publisher "Zishu Alliance" \
        --iso-volume "TIANSHU_OS" \
        --image-name "tianshu-$ed-$VER" \
        --bootappend-live "boot=live components quiet splash username=tianshu hostname=tianshu locales=zh_CN.UTF-8 timezone=Asia/Shanghai" \
        --mirror-bootstrap "${MIRROR}/" \
        --mirror-chroot "${MIRROR}/" \
        --mirror-chroot-security "${MIRROR_SEC}/" \
        --mirror-binary "${MIRROR}/" \
        --mirror-binary-security "${MIRROR_SEC}/" \
        --mirror-debian-installer "https://deb.debian.org/debian/"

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
