/* SPDX-License-Identifier: MIT
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 日期：2026
 * 作用：native C 骨架模块（drv）：分层接口的最小可编译实现
 * 能否删除：可删（规划中骨架）
 * 为什么：当前 CI 不编译 ctest、产品入口不调用；删除不影响现有 ISO，但为未来接入保留
 *
 * 职责：输入探测接口声明。
 * 所属层：drv
 */
#ifndef TS_DRV_INPUT_H
#define TS_DRV_INPUT_H
/* 输入设备探测骨架：evdev 节点存在性。
 * TODO(实现思路): 需要读取用户输入时扩展——
 *   1) ioctl EVIOCGNAME 取设备名，区分键盘/鼠标/触摸板；
 *   2) 按 struct input_event 读 type/code/value，键盘 code 经键表映射为动作；
 *   3) 多设备用 poll/select 汇总，映射表集中到 tianshu_const.h，
 *      本层只翻译原始事件，不承载业务逻辑。 */
int ts_input_probe(const char *node);
#endif
