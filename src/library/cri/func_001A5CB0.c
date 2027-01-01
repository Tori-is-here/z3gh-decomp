/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 strncmp_001287D8(s32, s32 *, s32);
s32 func_001A5BE8();
extern s32 D_0041F728;
s32 func_001A5CB0(s32 arg0, s32 arg1)
{
    s32 var_v0;

    if ((arg0 == 0) || (arg1 < 0)) {
        return 0;
    }
    var_v0 = func_001A5BE8(arg0, arg1);
    if (var_v0 != 0) {
        var_v0 = strncmp_001287D8(arg0 + 0x14, &D_0041F728, 1) == 0;
    }
    return var_v0;
}
