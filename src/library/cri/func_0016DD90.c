/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/ps2rna.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern s32 D_003D08D0;
extern s32 D_003D08D8;
extern s32 D_003D0900;
void func_0016DD90(u8 *arg0, int arg1)
{
    s32 v;

    if (D_003D08D8 == 1 && D_003D08D0 <= 0)
        return;
    v = *(s32 *)(arg0 + 0x54);
    if (v == arg1)
        return;
    if (D_003D0900 == 0 && arg1 == 1)
        return;
    *(s32 *)(arg0 + 0x54) = (s8)arg1;
}
