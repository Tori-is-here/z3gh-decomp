/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 ADXT_GetStat(s32);
s32 func_0018D548(u8 *arg0) { return ADXT_GetStat(**(s32 **)((u8 *)arg0 + 0x1CB4)) == 3; }
