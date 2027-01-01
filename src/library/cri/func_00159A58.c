/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_001563B0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern s32 D_00436970;
extern s32 D_00436978;
void func_00159A58(s32 arg0, int arg1, s32 arg2, int arg3)
{
    u8 *new_var;
    *((s32 *)(((u8 *)(&D_00436970)) + 0)) = arg0;
    *((s32 *)(((u8 *)(&D_00436970)) + 4)) = arg1;
    new_var = (u8 *)(&D_00436978);
    *((s32 *)(new_var + 4)) = arg3;
    if (1) {
        do {
        } while (0);
    }
    *((s32 *)(((u8 *)(&D_00436978)) + 0)) = arg2;
}
