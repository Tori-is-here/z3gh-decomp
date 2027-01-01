/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00191B00();
s32 func_001940A8();
s32 func_0019E0E8();
void func_001946A8(s32 arg0)
{
    s32 var_a2;
    s32 temp_v0;

    if (func_0019E0E8(arg0, 0x1C) != 0) {
        temp_v0 = func_00191B00(arg0);
        var_a2 = 1;
        if ((temp_v0 == 0) || (var_a2 = 0, (temp_v0 > 0)) || (temp_v0 != -1)) {
            func_001940A8(arg0, 5, var_a2);
        }
    }
}
