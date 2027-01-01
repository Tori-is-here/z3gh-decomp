/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/ps2rna.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00167438(s32, s32, s32, s32, s32);
extern s32 D_003D08D0;
extern s32 D_003D08D8;
void func_0016DC68(void)
{
    if ((D_003D08D8 != 1) || (D_003D08D0 > 0)) {
        func_00167438(0xD, 0, 0, 0, 0);
    }
}
