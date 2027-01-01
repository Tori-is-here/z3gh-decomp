/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg/kfiv_mpeg.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libmpeg/mpeg.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
#include "common.h"

s32 func_00108040(u8 *arg0, s32 arg1)
{
    s32 temp_v0;
    u8 *temp_v1;

    temp_v1 = *(u8 **)((u8 *)arg0 + 0x40);
    temp_v0 = *(s32 *)((u8 *)temp_v1 + 0xFC);
    *(s32 *)((u8 *)temp_v1 + 0xFC) = arg1;
    return temp_v0;
}
