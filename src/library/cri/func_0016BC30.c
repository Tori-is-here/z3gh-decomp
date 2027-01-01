/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/dtx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern s32 (*D_003CEE84)(s32, s32, s32);
extern s32 D_003CEE88;
void func_0016BC30(s32 arg0, s32 arg1)
{
    if (D_003CEE84 != NULL) {
        D_003CEE84(D_003CEE88, arg1, arg0);
    }
}
