/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sj.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_0016F188(u8 *arg0, s32 arg1)
{
    s32 (*temp_v0)(s32, s32);

    if (arg1 == 1) {
        return *(s32 *)((u8 *)arg0 + 0xC);
    }
    if (arg1 != 0) {
        temp_v0 = *(s32(**)(s32, s32))((u8 *)arg0 + 0x1C);
        if (temp_v0 != NULL) {
            temp_v0(*(s32 *)((u8 *)arg0 + 0x20), -3);
        }
    }
    return 0;
}
