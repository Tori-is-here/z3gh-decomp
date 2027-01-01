/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern void *D_003DE8D8;
s32 func_00191F78(u8 *arg0)
{
    s32 var_v0;
    D_003DE8D8 = arg0;
    var_v0 = -1;
    if (arg0 != ((void *)0)) {
        var_v0 = (var_v0 = (*((s32 *)(((u8 *)arg0) + 0x48))) != 0) ? (0) : (-1);
    }
    return var_v0;
}
