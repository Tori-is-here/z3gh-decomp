/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/dtx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern s32 (*D_003C9254)(s32, s32, s32);
extern s32 D_003C9258;
void func_001675D0(s32 arg0, s32 arg1)
{
    if (D_003C9254 != NULL) {
        D_003C9254(D_003C9258, arg1, arg0);
    }
}
