/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/ps2rna.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern s32 D_003D08D0;
extern s32 D_003D08D8;
s32 func_0016EC18(u8 *arg0)
{
    if (D_003D08D8 == 1 && D_003D08D0 <= 0) {
        return 0;
    }
    return *(s32 *)(arg0 + 0x34);
}
