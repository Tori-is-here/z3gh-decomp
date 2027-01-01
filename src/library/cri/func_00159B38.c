/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_001563B0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

u32 func_00159B38(u8 *arg0, s32 arg1)
{
    u8 **temp_a0;
    u8 *new_var;
    u8 *temp_a2;
    new_var = (u8 *)((*((s32 *)(((u8 *)arg0) + 0xC))) + (arg1 * 4));
    temp_a0 = *((u8 ***)(((u8 *)(*((u8 **)(new_var + 8)))) + 8));
    temp_a2 = *temp_a0;
    return (*((u32(**)(u8 **, s32, u8 *))(((u8 *)temp_a2) + 0x24)))(temp_a0, 0, temp_a2) >> 1;
}
