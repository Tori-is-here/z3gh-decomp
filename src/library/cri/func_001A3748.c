/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 *func_001A37A0();
s32 func_001A37F0(s32 *);
extern s32 D_003DEB50;
s32 *func_001A3748(void)
{
    s32 *temp_v0;
    temp_v0 = func_001A37A0();
    if (temp_v0 != ((void *)0)) {
        func_001A37F0(temp_v0);
        D_003DEB50 += 1;
        *temp_v0 = 1;
        return temp_v0;
    }
}
