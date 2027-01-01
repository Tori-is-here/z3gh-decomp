/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_0019E0E8(s32, s32);
s32 func_0018D790(s32);
s32 func_0018CC80(s32, s32 *);
void func_0018D4A0(s32);
void func_0018D570(s32, s32);
void func_0018D7C8(s32);
void func_0018D8A8(s32);
void func_0018CB48(s32);
s32 func_0018CBF0(s32 a0)
{
    s32 x;
    s32 r;

    if (func_0019E0E8(a0, 6) == 0) {
        return 0;
    }
    if (func_0018D790(a0) == 1) {
        return 0;
    }
    r = func_0018CC80(a0, &x);
    func_0018D4A0(a0);
    func_0018D570(a0, x);
    func_0018D7C8(a0);
    func_0018D8A8(a0);
    func_0018CB48(a0);
    return r;
}
