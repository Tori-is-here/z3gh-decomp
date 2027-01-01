/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg/kfiv_mpeg.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libmpeg/mpeg.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
#include "common.h"

s32 func_00107FC0(u8 *arg0, s64 arg1)
{
    u8 **new_var;
    u8 *temp_v1;
    new_var = (u8 **)(((u8 *)arg0) + 0x40);
    temp_v1 = *new_var;
    *((s32 *)(((u8 *)temp_v1) + 0x8C)) = 1;
    *((s64 *)(((u8 *)temp_v1) + 0x90)) = arg1;
    return 1;
}
