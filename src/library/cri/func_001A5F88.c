/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

u32 func_001A5BE8();
s32 func_001A6008(s32, s32, s32);
s32 func_001A5F88(s32 arg0, s32 arg1)
{
    if ((arg0 == 0) || (arg1 < 0)) {
        return 0;
    }
    if (func_001A5BE8() >= 2U) {
        return func_001A6008(arg0, arg1, 0x20);
    }
    return 0;
}
