/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/dtx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

int func_00167150(u8 *arg0, s32 arg1, s32 arg2)
{
    *((s32 *)(((u8 *)arg0) + 0x20)) = arg1;
    *((s32 *)(((u8 *)arg0) + 0x24)) = arg2;
}
