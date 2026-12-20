# GRUB / isolinux 视觉资源来源与授权

- **background.png / select_*.png / isolinux-splash-640x480.png**：由 `wallpapers/generate_assets.py` 基于天枢恒转曲 logo 与三阶紫罗兰色板生成，© 紫枢联合组织；无第三方开源许可证。
- **theme.txt / config.cfg / grub.cfg / theme.cfg / isolinux/*.cfg / syslinux_common/*.cfg**：本项目自写引导配置（AGPL-3.0-only 项目代码），仅引用 GRUB/syslinux 自带字体与模块。
- **字体**：GRUB 菜单使用 Debian GRUB 包内 `Unifont Regular 16`（非本仓库资产，随 Debian 包授权），避免 CJK 方框字；不随本仓库分发字体文件。
- 引导资源中**不含** Debian 螺旋、黄色图标或任何未知版权图片；来源为仓库 `logo/` 与 `wallpapers/generate_assets.py`。
