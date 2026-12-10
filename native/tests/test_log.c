/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 * 测试：模块骨架的最小可编译验证。
 * 契约：写入 2 字节后长度为 2。 */
#include "util/log.h"
int main(void){ ts_log_ring_t l; ts_log_init(&l); ts_log_write(&l,"ts");
 return ts_log_len(&l)==2?0:1; }
