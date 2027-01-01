/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 ADXT_GetNumSmpl(s32);
s32 ADXT_GetSfreq(s32);
void func_00190078(u8 *, s32, s32);
void func_0018CB48(u8 *a0)
{
    u8 *q = a0 + 0xCC0;
    s32 h = **(s32 **)(a0 + 0x1CB4);
    s32 n;
    s32 fr;
    if (*(s32 *)(q + 0x1E8) != *(s32 *)(q + 0x1EC)) {
        return;
    }
    n = ADXT_GetNumSmpl(h);
    fr = ADXT_GetSfreq(h);
    if (n <= 0 || fr <= 0) {
        return;
    }
    func_00190078(a0, n, fr);
}
