/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    s32 w[8];
} B32;
void func_0019F518(void *, s32 *, s32 *);
s32 func_0019E0E8(void *, s32);
s32 func_00196288(u8 *a0)
{
    B32 b;
    s32 x20;
    s32 x24;
    s32 x28;
    s32 p;

    if (*(s32 *)(a0 + 0xD28) == 0) {
        return 0;
    }
    b = *(B32 *)(a0 + 0xCDC);
    func_0019F518(&b, &x20, &x24);
    func_0019F518(a0 + 0xD2C, &x28, &x24);
    p = func_0019E0E8(a0, 0x35) * x24;
    if (x20 <= x28) {
        return 1;
    }
    if (x20 < x28 + p) {
        return 0;
    }
    return 1;
}
