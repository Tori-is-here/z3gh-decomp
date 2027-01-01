/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_001A4390(s32, s32, s32 *);
extern s32 D_0041F660;
s32 sfxcnv_CnvZbitToCft(u32 arg0)
{
    s32 var_v1;

    var_v1 = 1;
    if (arg0 != 0x10) {
        if (arg0 >= 0x11U) {
            var_v1 = 2;
            if (arg0 != 0x18) {
                var_v1 = 3;
                if (arg0 != 0x20) {
                    goto block_5;
                }
            }
        } else {
        block_5:
            func_001A4390(0, 0, &D_0041F660);
            var_v1 = 0;
        }
    }
    return var_v1;
}
