/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00199310(u8 *arg0, u8 *arg1)
{
    s32 new_var;
    s32 var_v0;
    var_v0 = 1;
    if (arg0 != ((void *)0)) {
        new_var = *((s32 *)(((u8 *)arg0) + 0x38));
        var_v0 = (*((s32 *)(((u8 *)arg1) + 0x38))) < new_var;
    }
    return var_v0;
}
