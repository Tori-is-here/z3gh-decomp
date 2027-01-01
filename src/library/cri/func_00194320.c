/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00191D58(s32, s32, s32);
s32 func_00191F78();
void func_00180590(s32, s32);
s32 func_00194320(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4)
{
    if (func_00191F78(a0) != 0) {
        return ((s32(*)(s32, s32, s32, s32, s32))func_00191D58)(0, 0xFF000184, a2, a3, a4);
    }
    func_00180590(**(s32 **)(a0 + 0x1C70), a1);
    return 0;
}
