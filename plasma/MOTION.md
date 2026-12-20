# 动效时长 / 缓动表（统一 ease-out，无回弹）

统一缓动目标：`cubic-bezier(0.22, 0.61, 0.36, 1)`。实现映射：Plymouth 用透明度/位移渐变曲线，SDDM 用 Qt `Easing.OutCubic`，KWin/Plasma 用合成器 out-cubic 默认曲线（`AnimationDurationFactor=1.0`）。**不使用** linear 循环、Back、Elastic、bounce。

| 阶段 | 元素 | 时长 | 错峰/位移 | 实现 |
|---|---|---|---|---|
| Plymouth ① | 紫丁香细线绽放 | 1.0s（48 帧≈20ms/帧） | 自中心向两侧生长，透明度 0→1 | `plymouth/themes/tianshu/line/line_00..47.png` + `tianshu.script` |
| Plymouth ② | 天 / 枢 / 恒 三字聚拢 | 1.0s | 0 / 120ms / 240ms 错峰；细线在 0.42s 内淡出 | 同上精灵透明度 |
| Plymouth ③ | 副标淡入 + 静置 | 0.6s（总时长≈3s） | 淡入后静置，不循环 | 同上 tagline 精灵 |
| Plymouth 精简 | 仅天枢恒标记淡入 | ≈300ms（15 帧@50Hz） | 无位移、无循环 | `tianshu-reduced.script` |
| SDDM | 背景慢速显影 | 700ms | 预模糊静态图，无实时模糊计算 | `configs/kde/sddm/Main.qml` |
| SDDM | 卡片淡入 + 上浮 | 420ms | 8→16px 级（10px） | `ParallelAnimation` + `Translate` |
| SDDM | 头像淡入 | 360ms | 8px 上浮 | 同上 |
| SDDM | 时钟淡入 | 520ms | 无位移、30s 静默更新时间 | 同上 |
| SDDM | 输入框聚焦柔化 | 200ms | 边框色/2px、微缩放 1.006 | `Behavior` + `OutCubic` |
| SDDM | 按钮 hover / pressed | 150ms / 120ms | 色变 / 0.985 轻压 | `Behavior` + `OutCubic` |
| 桌面（KWin） | 窗口打开/关闭 | 250–300ms（KWin 默认倍率 1.0） | 0.96→1 微缩放 / 淡入 | `configs/kde/kwinrc` scale+fade 插件 |
| 桌面（Plasma） | 菜单/提示/下拉 | 120–180ms | 淡入 | `AnimationDurationFactor=1.0` |
| 桌面 | 选中态过渡 | 160ms | 颜色 `#CEC5DB` | KDE 色板 + Qt 动画 |
| 登录→桌面 | SDDM 退出淡出 + KWin 窗口淡入 | 约 300ms 叠加 | 无跳变 | Plymouth quit + KWin fade |

## 降级（不新增独立开关）

触发条件（任一）：内核参数 `tianshu.reduce_motion=1`；`MemTotal < 1.5GiB`；系统 reduce-motion（GNOME 兼容键 `org.gnome.desktop.interface enable-animations=false`）。

| 场景 | 行为 |
|---|---|
| 开机动画 | 由 initramfs `0tianshu-motion` 切到 `tianshu-reduced`，跳过三段，只保留天枢恒淡入 |
| 桌面 | `tianshu-motion-profile` 关闭 scale/slide/magiclamp/wobbly，保留 fade（基础淡入） |
| 壁纸 | 切换 `tianshu-solid-violet-1920x1080.png` 纯色，不做渐变/光晕计算 |
| 动效开关 | 无新增独立开关；尊重系统 reduce-motion 与低内存自动降级 |

**未实现**：桌面图标/面板 30–60ms 逐项错峰（Plasma 原生桌面容器不暴露该接口）；当前为整体淡入，已在自检中标为未覆盖。
