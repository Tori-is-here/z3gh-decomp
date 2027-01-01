/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg/kfiv_mpeg.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libmpeg/mpeg.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
#include "common.h"

s32 func_00107FD8(u8 *arg0)
{
    u8 *temp_v1;
    temp_v1 = *((u8 **)(((u8 *)arg0) + 0x40));
    *((s32 *)(((u8 *)temp_v1) + 0x8C)) = 0;
    *((s64 *)(((u8 *)temp_v1) + 0x90)) = 0;
    return 1;
}
