/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00176790(s32, s32, s32, s32);
s32 func_00197070(u8 *p)
{
    s32 *a = (s32 *)(p + 0x31EC);
    u8 *t = p + 0xD80;
    s32 *f = (s32 *)(p + 0xDD8);
    if (a[1] < 0) {
        return 0;
    }
    if (*f != 0) {
        return 0;
    }
    return func_00176790(a[1], a[2], *(s32 *)(t + 0x24), *(s32 *)(t + 0x28)) == 0;
}
