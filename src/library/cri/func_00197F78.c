/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_0018F188(void *, s32, u32 *);
u32 func_00194FB0(u32 *, s32, s32 *);
void func_00198068(void *, s32);
s32 func_00197F78(u8 *a0, s32 a1, s32 a2)
{
    u32 b[8];
    s32 c[4];
    u32 x;
    s32 n;

    if (func_0018F188(a0, *(s32 *)(a0 + 0x1C78), b)) {
        return 0;
    }
    if (b[1] == 0) {
        return 0;
    }
    x = func_00194FB0(b, a2, c);
    if (x == 0) {
        n = b[1] + b[3] - 3;
        if (n < 0) {
            n = 0;
        }
    } else if (x >= b[0] && x < b[0] + b[1]) {
        n = x - b[0];
    } else if (x >= b[2] && x < b[2] + b[3]) {
        n = x - b[2] + b[1];
    } else {
        n = 0;
    }
    func_00198068(a0, n);
    return n;
}
