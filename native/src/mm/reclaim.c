/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 */
#include "mm/reclaim.h"
int ts_reclaim_need(unsigned int avail_mib){ return avail_mib < TS_RECLAIM_WATERMARK_MIB ? 1 : 0; }
