/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/ps2rna.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern s32 D_003D08D0;
extern s32 D_003D08D8;
void func_0016EAA0(s32 arg0, s32 arg1, s32 arg2)
{
    int new_var;
    int *new_var2;
    s32 temp_v0;
    if ((D_003D08D8 != 1) || (D_003D08D0 > 0)) {
        temp_v0 = (arg2 >= (-0xF)) ? (arg2) : (-0xF);
        temp_v0 = (temp_v0 >= 0x10) ? (0xF) : (temp_v0);
        new_var = temp_v0;
        *((s32 *)(((u8 *)((arg1 * 4) + arg0)) + 0x44)) = (s32)(*(new_var2 = &new_var));
    }
}
