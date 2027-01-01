/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

void func_001A4CB0(s32, s32, s32 *, s32 *);
void func_001A5298(s32, s32, s32, s32 *);
void func_001A5248(s32 a0, s32 a1, s32 *out)
{
    s32 x, y;
    *out = 0;
    func_001A4CB0(a0, a1, &x, &y);
    func_001A5298(a0, x, y, out);
}
