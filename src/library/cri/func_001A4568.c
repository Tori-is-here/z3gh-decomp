/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

void func_001A4568(s32 *a0, s32 *a1, s32 *a2)
{
    s32 t;
    a0 += 5;
    if (a0[0] != 1) {
        *a1 = 0;
        *a2 = 0;
        return;
    }
    t = a0[1];
    *a2 = a0[2];
    *a1 = t;
}
