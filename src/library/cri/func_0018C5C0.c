/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_0015E158();
s32 func_0015E178();
s32 func_0015E950();
s32 func_0018C5C0(s32 arg0, s32 arg1, s32 arg2)
{
    s32 new_var;
    s32 temp_a1;
    s32 temp_v0;
    if (arg2 != 0) {
        goto block_3;
    }
    func_0015E158(arg0, arg1);
    goto block_9;
block_3:
    if (arg2 == 1) {
        goto block_5;
    }

    goto block_7;
block_5:
    func_0015E158(arg0, func_0015E178() + arg1);

    goto block_9;
block_7:
    if (arg2 != 2) {
        goto block_9;
    }

    temp_v0 = func_0015E950();
    temp_a1 = temp_v0 + 0x7FF;
    new_var = (s32)((temp_a1 < 0) ? (temp_v0 + 0xFFE) : (temp_a1));
    func_0015E158(arg0, (new_var >> 0xB) + arg1);
block_9:
    return 0;
}
