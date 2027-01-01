/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_001563B0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

u32 func_00170AC0(s32, s32);
u32 func_00159B78(u8 *arg0, s32 arg1)
{
    int new_var;
    new_var = 1;
    return func_00170AC0(
               *((s32 *)(((u8 *)(*((u8 **)(((u8 *)((*((s32 *)(((u8 *)arg0) + 0xC))) + (arg1 * 4))) - -8)))) +
                         4)),
               1) >>
           new_var;
}
