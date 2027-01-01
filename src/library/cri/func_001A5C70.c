/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern s32 D_0041F710;
s32 strncmp_001287D8(s32, s32 *, s32);
s32 func_001A5C70(s32 arg0, s32 arg1)
{
    if ((arg0 == 0) || (arg1 < 0)) {
        return 0;
    }
    return strncmp_001287D8(arg0 + 0x13, &D_0041F710, 1) == 0;
}
