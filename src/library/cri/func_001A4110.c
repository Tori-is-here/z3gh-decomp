/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern s32 D_003DEC28;
void func_001A4110(s32 arg0, s32 arg1)
{
    s32 *new_var;
    *((s32 *)(((u8 *)(&D_003DEC28)) + 0)) = arg0;
    new_var = (s32 *)(((u8 *)(&D_003DEC28)) + 4);
    *new_var = arg1;
}
