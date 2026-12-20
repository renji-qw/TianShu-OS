# Plasma 6 全局视觉实现

## 色板映射（唯一来源：`logo/`、`wallpapers/`、`configs/kde/TianShuPurple.colors`）

| 角色 | 色值 | 落点 |
|---|---|---|
| 主背景 | `#E2D0E8` | Plasma View 背景、SDDM 输入框、壁纸主色 |
| 侧边栏 | `#D8D1E6` | View Alternate、ComboBox 底、壁纸过渡 |
| 选中态 | `#CEC5DB` | KDE Selection 背景、KWin 非活动窗口底色 |
| 高对比强调（深紫，派生） | `#5A2E7A` | GRUB 选中条、SDDM 按钮/焦点、标题文字 |
| 成功 / Safe | `#A7BFA0` | 成功语义、Safe Graphics 提示点 |
| 警告 / logo 星点 | `#D4AF37` | 警告语义、壁纸芥末黄小圆 |
| 卡片 / 正文 / 深藏青 | `#F5EFE6` / `#2C2C2C` / `#1F2A5C` | SDDM 卡片、KDE 正文、暗色强调 |

比例：紫罗兰系约 60%，辅助中性色约 30%，强调色 <10%。正文为炭灰 `#2C2C2C`，非纯黑。

## 文件落点

- `configs/kde/TianShuPurple.colors` → `/usr/share/color-schemes/TianShuPurple.colors`（Plasma 全局色）
- `configs/kde/kdeglobals` → `/etc/xdg/kdeglobals`（配色、字体、动画倍率 1.0）
- `configs/kde/kwinrc` → `/etc/xdg/kwinrc`（Blur 12、圆角 12px、淡入/缩放开启，wobbly 关闭）
- `wallpapers/png/tianshu-dawn-1920x1080.png` → `/usr/share/backgrounds/tianshu/`（静态壁纸）
- `wallpapers/png/tianshu-solid-violet-1920x1080.png` → 同上（低内存纯色降级）
- `wallpapers/png/tianshu-login-blur-1920x1080.png` → 同上（SDDM/LightDM 毛玻璃背景）

宽高比适配：壁纸 1920×1080，4K 源图在 `wallpapers/png/tianshu-dawn-3840x2160.png`；Plasma 默认 PreserveAspectCrop，不拉伸图标。图标用深紫简化标，光标沿用系统 `breeze_cursors`（去饱和、无第三方素材）。

## 毛玻璃标题栏说明

KWin 合成器启用 Blur（强度 12）与圆角插件（半径 12px），窗口装饰沿用 Breeze 深色文字方案；标题栏的半透明观感由合成模糊与 `#E2D0E8` 系配色共同实现，不引入第三方 Aurorae 素材。低内存/老硬件时由 `config/hooks/normal/0100-tianshu.chroot` 注入的 `tianshu-motion-profile` 关闭缩放/滑动等非必要动效，并切换纯色壁纸。

## 未覆盖

- Plasma 桌面图标与面板的 **30–60ms 逐项错峰**未实现：Plasma 原生桌面容器不暴露逐项延迟接口，当前为整体淡入；见 `plasma/MOTION.md` 与自检清单。
- 旧硬件真实帧率：未验证（无对应硬件）。
