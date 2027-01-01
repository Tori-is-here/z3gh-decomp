/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_0019E0E8(void *, s32);
s32 func_00193000(void *, s32, s32, s32, s32);
s32 func_00192990(u8 *a0, s32 a1, s32 a2, s32 a3, s32 n)
{
    u8 *s;
    u8 *o;
    s32 r;
    s32 a;
    s32 b;

    if (func_0019E0E8(a0, 6) == 0)
        return 1;
    s = a0 + 0x1C24;
    o = *(u8 **)(s + 8);
    if (*(s32 *)(o + 0x2C) == -1)
        *(s32 *)(o + 0x2C) = a1;
    if (*(s32 *)(o + 0x24) == -1)
        *(s32 *)(o + 0x24) = a1;
    r = func_0019E0E8(a0, 0x1E);
    if (r != -1) {
        if (func_0019E0E8(a0, 0x37) != 0 ? a1 < *(s32 *)(o + 0x1C) : a1 == *(s32 *)(o + 0x24))
            *(s32 *)(o + 0x2C) = r;
    }
    *(s32 *)(o + 0x1C) = a1;
    if (*(s32 *)(o + 0x2C) != a1)
        return 1;
    if (n >= 0) {
        a = *(s32 *)(o + 0xC);
        b = *(s32 *)(o + 0x10);
        if (n < a)
            a = n;
        if (n < b)
            b = n;
        n -= a;
        *(s32 *)(o + 0xC) = a;
        *(s32 *)(o + 0x10) = b;
    }
    return func_00193000(a0, *(s32 *)(s + 0x18), a2, a3, n);
}
