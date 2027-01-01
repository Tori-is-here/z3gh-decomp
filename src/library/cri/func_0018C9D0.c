/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 litodp(s32);
s32 func_0011F598(s32);
float dptofp(s32);
void func_00160E68(s32, s32, s32);
void func_0018C9D0(u8 *a0, s32 a1)
{
    s32 h;
    float f;
    s32 hi;

    h = **(s32 **)(a0 + 0x1CB4);
    if (h) {
        f = (dptofp(func_0011F598(litodp(a1))) - 6.907755f) * 1731.2341f;
        hi = (s32)(f * 0.01f);
        func_00160E68(h, hi, (s32)f - hi * 100);
    }
}
