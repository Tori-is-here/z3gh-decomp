/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg/kfiv_mpeg.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libmpeg/mpeg.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
#include "common.h"

s32 func_00106E78(void *);
s32 func_00107D98(u8 *arg0, u32 arg1)
{
    u8 *temp_a0;

    temp_a0 = *(u8 **)((u8 *)arg0 + 0x40);
    if (arg1 >= 2U) {
        return -1;
    }
    *(u32 *)((u8 *)temp_a0 + 0x87C) = arg1;
    func_00106E78(temp_a0);
    return 1;
}
