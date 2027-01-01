/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_0018F188(s32, s32, s32 *);
s32 func_0018FE98(s32 a0, s32 a1)
{
    s32 buf[8];
    func_0018F188(a0, a1, buf);
    return buf[1] + buf[3];
}
