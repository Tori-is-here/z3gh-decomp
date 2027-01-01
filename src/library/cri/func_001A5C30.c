/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 strncmp_001287D8(s32, s32 *, s32);
extern s32 D_0041F6F8;
s32 func_001A5C30(s32 arg0, s32 arg1)
{
    if ((arg0 == 0) || (arg1 < 0)) {
        return 0;
    }
    return strncmp_001287D8(arg0 + 0x12, &D_0041F6F8, 1) == 0;
}
