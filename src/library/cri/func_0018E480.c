/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00191D58(s32, s32);
s32 func_00191F78();
s32 func_0019E0E8(void *, s32);
s32 func_0018E480(u8 *arg0)
{
    s32 var_v0;
    if (func_00191F78() != 0) {
        func_00191D58(0, 0xFF0001A4);
        return 0;
    }
    var_v0 = func_0019E0E8(arg0, 6);
    if (var_v0 != 0) {
        var_v0 = (*((s32(**)(u8 *))(((u8 *)(*((u8 **)(((u8 *)arg0) + 0x1DC4)))) + 0x10)))(arg0);
        return var_v0;
    }
}
