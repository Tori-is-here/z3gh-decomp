/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/ps2rna.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern s32 D_003D08D0;
extern s32 D_003D08D8;
s32 func_0016ECB0(u8 *arg0)
{
    s32 var_v0;
    if ((D_003D08D8 != 1) || ((var_v0 = 0, D_003D08D0 > 0))) {
        var_v0 = *((s32 *)(((u8 *)arg0) + 0x60));
        return var_v0;
    }
    if (D_003D08D8) {
        return var_v0;
    } else {
    }
}
