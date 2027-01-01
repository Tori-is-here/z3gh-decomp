/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00191D58(s32, s32, s32);
s32 func_00195968(s32 a0, u32 a1, s32 a2, s32 a3)
{
    switch (a1) {
    case 0:
        return 0;
    case -2:
        if (a2 > 0) {
            return 0;
        }
        return ((s32(*)(s32, s32))func_00191D58)(a0, a1);
    case -3:
        if (a2 > 0) {
            return 0;
        }
        return ((s32(*)(s32, s32))func_00191D58)(a0, a1);
    default:
        return ((s32(*)(s32, s32))func_00191D58)(a0, a3);
    }
}
