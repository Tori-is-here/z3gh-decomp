/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg/kfiv_mpeg.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libmpeg/mpeg.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
#include "common.h"

s32 func_00107180();
s32 func_00107BA8(u8 *arg0, s32 arg1, s32 arg2)
{
    s32 new_var;
    s32 temp_v1;
    temp_v1 = arg2 + 0x13;
    new_var = (temp_v1 > (-1)) ? (temp_v1) : (arg2 + 0x22);
    func_00107180(*((s32 *)(((u8 *)arg0) + 0x40)), arg1, (((s32)new_var) >> 4) * 0x10);
    return 1;
}
