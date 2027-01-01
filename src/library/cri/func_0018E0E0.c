/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

void func_0018E128(s32, u8 *, s32);
void func_0018E0E0(u8 *a0, s32 a1)
{
    s32 *q = *(s32 **)(a0 + 0x1CB4);
    u8 *p = a0 + 0xFA0;
    s32 h = q[0];
    if (a1 == 0 && q[0x2C / 4] == 1) {
        return;
    }
    func_0018E128(h, p, a1);
}
