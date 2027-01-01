/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_0018FE38(u8 *, s32);
s32 func_00193518(u8 *p)
{
    s32 *q = (s32 *)(p + 0x1C24);
    s32 a = func_0018FE38(p, q[6]);
    s32 b = func_0018FE38(p, q[5]);
    return a | b | func_0018FE38(p, q[7]);
}
