/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 *func_001A4AE8();
s32 func_001A4B38(s32 *);
extern s32 D_003DF0C8;
s32 *func_001A4A90(void)
{
    s32 *temp_v0;
    temp_v0 = func_001A4AE8();
    if (temp_v0 != ((void *)0)) {
        func_001A4B38(temp_v0);
        D_003DF0C8 += 1;
        *temp_v0 = 1;
        return temp_v0;
    }
}
