/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_001A5518(u8 *arg0)
{
    f32 new_var;
    s32 var_v0;
    new_var = *((f32 *)(((u8 *)arg0) + 0x40));
    var_v0 = 1;
    if (((*((f32 *)(((u8 *)arg0) + 0x3C))) == 0.0f) && (new_var == 0.0f)) {
        var_v0 = 0;
    }
    return var_v0;
}
