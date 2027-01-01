/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern s32 D_004457F0[];
s32 func_00191190(s32, s32);
void func_001907E0(s32, s32, s32 *);
void func_00190728(s32 a0, s32 a1, s32 *a2)
{
    s32 i;
    s32 sz;

    i = 0;
    sz = a2[4];
    while (!func_00191190(a0, a1)) {
        a1 -= sz;
        a0 += sz;
        if (i >= 3) {
            return;
        }
        if (a1 <= 0) {
            return;
        }
        i++;
    }
    func_001907E0(a0, a1, D_004457F0);
    if (D_004457F0[0] == 0) {
        return;
    }
    if (D_004457F0[3] > 0) {
        a2[7] = D_004457F0[3];
    }
}
