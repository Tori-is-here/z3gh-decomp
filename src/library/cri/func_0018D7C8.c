/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 *func_0018E2C8(u8 *);
s32 func_0018D880(s32);
s32 ADXT_GetSfreq(s32);
s32 ADXT_GetNumSmpl(s32);
s32 ADXT_GetNumChan(s32);
void func_0018D7C8(u8 *a0)
{
    s32 *s = func_0018E2C8(a0);
    s32 h;
    if (s == 0 || s[0] != 0) {
        return;
    }
    h = **(s32 **)(a0 + 0x1CB4);
    if (func_0018D880(h) == 0) {
        return;
    }
    s[4] = ADXT_GetSfreq(h);
    s[5] = ADXT_GetNumSmpl(h);
    s[3] = ADXT_GetNumChan(h);
    s[1] = s[4] * s[3] * 9 / 16;
    s[2] = 1;
    s[0] = 1;
}
