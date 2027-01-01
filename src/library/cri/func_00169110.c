/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/dtx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern s32 (*D_003CA0EC)(s32, s32, s32);
extern s32 D_003CA0F0;
void func_00169110(s32 arg0, s32 arg1)
{
    if (D_003CA0EC != NULL) {
        D_003CA0EC(D_003CA0F0, arg1, arg0);
    }
}
