/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg/kfiv_mpeg.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libmpeg/mpeg.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
#include "common.h"

void func_00107D28(u8 *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    u8 **new_var;
    u8 *temp_v0;
    new_var = (u8 **)(((u8 *)arg0) + 0x40);
    do {
        temp_v0 = *new_var;
        *((s32 *)(((u8 *)temp_v0) + 0xB0)) = arg3;
        *((s32 *)(0xA8 + ((u8 *)temp_v0))) = arg1;
    } while (0);
    *((s32 *)(((u8 *)temp_v0) + 0xAC)) = arg2;
}
