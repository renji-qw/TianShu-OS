# 天枢恒 Logo 授权与处理报告

- **权利声明**：© 2026 紫枢联合组织（Zishu Alliance）。本目录所有派生图均为用户提供的定稿原稿的转曲/简化/多尺寸导出；**不引入任何第三方开源许可证**，不随镜像分发字体文件。
- **原稿**：`tianshu-heng-original.svg`，逐字节保留；SHA-256 `60e224a78fd6dae9e0707476f72eaa6292c7a67778c7616a056df5732212b807`。
- **字体依赖处理**：原稿内 3 个 `@font-face` WOFF2（HarmonyOSBlack、HarmonyOSSCBlack、汉仪菱心体 HYLingXinSquare 95W）已由 fontTools 提取后逐字转成 `<path>`；派生文件只含 `<path>`/`<rect>`，无 `<text>`、`@font-face`、`style` 或外部字体引用。字体二进制**未打包进镜像或仓库**。字体著作权仍归各自权利人；若对外单独分发矢量原稿或字体，请另行确认授权（尤其汉仪菱心体为商用字体）。
- **SVG 清理（弱解析器适配）**：转曲 SVG 无编辑器元数据、无嵌套 `<g>`、坐标四舍五入到 2 位小数；保留原稿背景色块以复现原稿外观。透明深紫/奶油白版本为单 `<path>`，便于 GRUB/Plymouth/桌面叠加。
- **简化单色标**：`tianshu-heng-mark-{mono,light}.svg` 从「天」字形裁切并加 60px 留白导出，粗笔画、去细节，专供 64×64 GRUB 角标及低分辨率场景；原稿 SVG 用于壁纸/Plymouth/SDDM/桌面大尺寸。
- **PNG 尺寸**：`png/tianshu-heng-outlined-{2048,1024,512}.png`（原稿外观）、`png/tianshu-heng-transparent-{dark,light}-{1024,512,256}.png`（透明底）、`png/tianshu-heng-mark-{mono,light}-{64,128,256,512}.png`（简化角标）。
- **生成工具**：`generate_logo.py`（开发期使用，不入镜像）依赖 fontTools/cairosvg；原稿不重绘。
