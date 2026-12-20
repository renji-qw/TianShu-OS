<div align="center">

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:E2D0E8,50:D8D1E6,100:CEC5DB&text=TianShu%20OS&desc=%E5%A4%A9%E6%9E%A2%20%C2%B7%20%E6%B6%8C%E7%8E%B0%E5%BC%8F%E6%93%8D%E4%BD%9C%E7%B3%BB%E7%BB%9F&fontColor=2A2438&fontSize=60&descSize=16&descAlignY=70&animation=twinkling" width="100%" />

<p align="center"><img src="assets/logo-tianshuheng.png" width="100%" alt="天枢恒 · Serene · Resilient · Essential"></p>

*“玄之又玄，众妙之门。”*

[![Star](https://img.shields.io/badge/Star-结个善缘-E2D0E8?style=flat-square&logo=github&logoColor=0A0A0A&labelColor=E2D0E8)](#)
[![License](https://img.shields.io/badge/License-AGPL--3.0-0A0A0A?style=flat-square)](#)

</div>

---

### 序 · 缘起：紫气东来

<p align="center"><img src="assets/logo-origin.png" width="100%" alt="天枢 OS 诞生计划"></p>

<p align="center"><sub>诞生计划 · Peace · Co-creation · Openness</sub></p>

*“上善若水。水善利万物而不争。”*

现代操作系统往往用强制公平的算法切割算力，冰冷且焦躁。我是一名研究毒理与环境科学的道士，也是一名摄影生。在无数次被工业极客系统的黑框折磨后，我决定自己造一个。

以西北清晨 6:58 自然光下的紫丁香为引，便有了这方天地。

<br>

<div align="center">

### 视觉 · 三阶紫罗兰

摒弃一切高饱和度的刺眼色彩，系统全局仅保留三种极简阶调，配合 KDE Plasma 6 的全局毛玻璃与 12px 柔和圆角。

| 色彩阶级 | 视觉呈现 | 应用场景 | HEX 色值 |
| :---: | :--- | :--- | :--- |
| **第一阶** · 薄暮丁香紫 | <div align="center"><div style="width:80px;height:30px;background-color:#E2D0E8;border-radius:4px;"></div></div> | 主背景 | `#E2D0E8` |
| **第二阶** · 暮色灰紫 | <div align="center"><div style="width:80px;height:30px;background-color:#D8D1E6;border-radius:4px;"></div></div> | 侧边栏 | `#D8D1E6` |
| **第三阶** · 薰衣草灰 | <div align="center"><div style="width:80px;height:30px;background-color:#CEC5DB;border-radius:4px;"></div></div> | 选中态 | `#CEC5DB` |

</div>

> 两份定稿 SVG 已就位，Plymouth 深紫罗兰输出与 tagline 已验证无乱码、对比度良好；手写体 `assets/tianshu-font.ttf`（须 OFL 等自由授权）仍待补，可一键替换、不阻塞构建；标识采鼠尾草绿×淡紫×奶黄的克制撞色，与三阶紫罗兰界面同源。

---

### 基 · 筑基：厚德载物

*“飘风不终朝，骤雨不终日。”*

原生 Arch 的滚动更新极易让系统崩坏（滚挂）。故**弃 rolling，自持 Debian stable(trixie) 定点底座**。
Debian 定点底座强制 Btrfs 筋骨，每逢更新，必先静默打一重“快照”。若真遇外邪入侵致系统崩溃，只需在 GRUB 中一键逆转，瞬间恢复如初 —— 稳健底座上的双保险。

放弃了对 UEFI 极度挑剔的 `systemd-boot`，回归宽厚包容的 `GRUB`。兼容 Windows 双系统，是为顺应世间万物的法门。

底盘选 Debian，非仅因其稳——更因其架构中立：同一套符印、同一套 core、同一条 apt 源，可从 x86 平滑渡于 ARM。

---

### 魂 · 阵图：中宫黑板与五行演算

*“致虚极，守静笃。万物并作，吾以观复。”*

天枢 OS 的灵魂（`tianshu_core`），是一套由纯 Rust 手工锻造的动力学引擎。
它摒弃了传统的单线程阻塞，采用了硬件级的**“四象阵”**：中宫置一“黑板”，青龙（采集）、朱雀（计算）、白虎（动作）、玄武（超度）四组线程借由事件中断并行不悖。

在此阵图之上，手推五组微积分动力学方程，模拟天地生灵的代谢全量实装

### 器 · 持修：少则得，多则惑

*“为学日益，为道日损。”*

天枢 OS 的镜像，被极力克制在 **1.5 GB**。

我们拒绝在镜像中塞满冗余商店与无用驱动。插盘点火，直入安装向导；欲先试者可选 Live 试用；输入法等生态最小离线预置，联网续静默补齐。

装完即用，不染纤尘。

> **当前进度**：构建层已迁 Debian stable(trixie) 定点底座，GRUB 双引导回归，Plymouth 开机动画已验证；GRUB 主题与 SDDM 在 UEFI/Legacy QEMU 双模式校验中，未验部分一律标注「未验证」。

> **告诫**：此版本尚在筑基期（Beta 测试），切勿装于承载你毕生心血的生产力主力机上。

---

### 问 · 叩问玄机

<details>
<summary><b>问：此系统有何硬件门槛？</b></summary>
<p>答：极轻。1G 内存可开机，2G 内存顺滑运行，毛玻璃视内存自动让位。然，实体机测试请用闲置旧物，切勿拿存有毕业论文的机器试法。</p>
</details>

<details>
<summary><b>问：为何非要联网下载生态？</b></summary>
<p>答：少则得，多则惑。磁盘写入的二十多分钟，足够安装器在后台吸取你所需的天地灵气（网络包）。强行塞满 U 盘，徒增累赘。</p>
</details>

<details>
<summary><b>问：非科班出身，如何保 Rust 内核不崩？</b></summary>
<p>答：修道之人，讲究千锤百炼。代码在云端经历了 GitHub Actions 千百次的雷劫。若遇外魔（Bug），欢迎提 PR 助我除魔。</p>
</details>

<details>
<summary><b>问：此法宝，作价几何？</b></summary>
<p>答：上善若水。完全开源，完全免费（AGPL-3.0-only）。你若有缘，点个 Star 即可；若想同行，随时欢迎。</p>
</details>

<br>

<div align="center">

<img src="https://capsule-render.vercel.app/api?type=rect&color=0:E2D0E8,50:D8D1E6,100:CEC5DB&height=100&section=footer&text=%E2%80%9C%E8%AE%B2%E4%B8%8D%E9%80%9A%E7%89%A9%E7%90%86%EF%BC%8C%E5%B0%B1%E7%94%A8%E7%89%A9%E7%90%86%E6%9D%A5%E8%AE%B2%E3%80%82%E2%80%9D&fontSize=24&fontColor=2A2438" width="100%" />

<sub>© 2026 紫枢联合组织 (Zishu Alliance)</sub>

</div>
