/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/ps2rna.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern s32 D_003D08D0;
extern s32 D_003D08D8;
void func_0016E450(u8 *arg0, unsigned int arg1)
{
    u8 *new_var;
    s8 *new_var2;
    if ((D_003D08D8 != 1) || (D_003D08D0 > 0)) {
        new_var = arg0;
        new_var2 = (s8 *)(((u8 *)new_var) + 0x30);
        *new_var2 = arg1;
    }
}
