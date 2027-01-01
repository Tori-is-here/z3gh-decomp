/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_001A5C70(s32, s32);
void func_001A4930(u8 *arg0)
{
    u8 *new_var;
    new_var = arg0 + 0x5C;
    func_001A5C70(*((s32 *)(((u8 *)arg0) + 0x5C)), *((s32 *)(((u8 *)new_var) + 4)));
}
