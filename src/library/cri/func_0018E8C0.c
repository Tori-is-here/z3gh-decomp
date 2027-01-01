/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

void func_0018EA20(s32 *, s32 *, s32);
s32 func_0018EA60(s32, s32 *, s32 *, s32, s32);
s32 func_00191D58(void *, s32);
void func_0018EC28(void *, s32, s32 *, s32 *, s32);
void func_0018ECE0(s32, s32 *, s32 *, s32);
void func_0018EE08(s32, s32 *, s32 *, s32);
s32 func_0018E8C0(void *a0, s32 a1, s32 *a2)
{
    s32 buf[8];
    s32 *p;
    s32 r0;
    s32 r1;
    s32 r2;

    p = a2 + 2;
    func_0018EA20(buf, p, a2[1]);
    r0 = func_0018EA60(a1, buf, p, 0, p[0] % a2[10]);
    r1 = func_0018EA60(a1, buf, p, 1, 0x800);
    r2 = func_0018EA60(a1, buf, p, 2, 0);
    if (r0 || r1 || r2) {
        return func_00191D58(a0, 0xFF00040A);
    }
    func_0018EC28(a0, a1, buf, p, 3);
    func_0018ECE0(a1, buf, p, 4);
    func_0018EC28(a0, a1, buf, p, 5);
    func_0018ECE0(a1, buf, p, 6);
    func_0018EE08(a1, buf, p, 7);
    return 0;
}
