/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/ps2rna.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern s32 D_003D08D0;
extern s32 D_003D08D8;
void func_0016EA60(u8 *arg0, s32 arg1)
{
    unsigned int new_var;
    s32 temp_a1;
    if ((D_003D08D8 != 1) || (D_003D08D0 > 0)) {
        new_var = 0x3E7;
        temp_a1 = (arg1 > 0) ? (0) : (arg1);
        *((s32 *)(((u8 *)arg0) + 0x3C)) = (s32)((temp_a1 < (-0x3E7)) ? (-new_var) : (temp_a1));
    }
}
