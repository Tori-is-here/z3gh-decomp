/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00194840(s32);
s32 func_00194888(s32);
s32 func_00198E80();
s32 func_001947E0(s32 arg0)
{
    if ((func_00198E80() != 0) || ((func_00194840(arg0) != 0) && (func_00194888(arg0) != 0))) {
        return 1;
    }
    return 0;
}
