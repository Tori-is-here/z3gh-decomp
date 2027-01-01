/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_0018F170(s32, s32, s32 *);
s32 func_0018FEC0(s32 a0, s32 a1)
{
    s32 buf[8];
    func_0018F170(a0, a1, buf);
    return buf[1] + buf[3];
}
