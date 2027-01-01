/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg/kfiv_mpeg.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libmpeg/mpeg.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
#include "common.h"

s32 func_00107348();
void func_00107C30(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    s32 temp_a1;
    s32 *new_var;
    u8 *temp_a3;
    temp_a3 = *((u8 **)(((u8 *)arg0) + 0x40));
    temp_a1 = (arg1 & 0x0FFFFFFF) | 0x20000000;
    *((s32 *)(((u8 *)temp_a3) + 0xF8)) = arg2;
    *((s32 *)(((u8 *)temp_a3) + 0xEC)) = temp_a1;
    *((s32 *)(((u8 *)temp_a3) + 0xF0)) = 0;
    do {
        *((s32 *)(((u8 *)temp_a3) + 0xC4)) = 0;
        *((s32 *)(((u8 *)temp_a3) + 0xF4)) = 0;
    } while (0);
    new_var = &arg6;
    func_00107348(arg0, temp_a1, arg2, temp_a3, arg4, arg5, *new_var, arg7);
}
