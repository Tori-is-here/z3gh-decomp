/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern s32 D_003DF0C8;
void func_001A4B48(s32 *p)
{
    if (p != 0) {
        *p = 0;
        __asm__ volatile("");
        D_003DF0C8--;
    }
}
