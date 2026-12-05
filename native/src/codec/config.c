/* SPDX-License-Identifier: AGPL-3.0-only
 * Copyright (C) 2026 紫枢联合组织 (Zishu Alliance)
 */
#include "codec/config.h"
#include <string.h>
int ts_config_enabled(const char *value){ return value && strcmp(value,"1")==0 ? 1 : 0; }
