/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/ps2rna.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* func_003383B0: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/00323a00.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

extern int D_003D08D8;
extern int D_003D08D0;
int func_0016E5E0(int a0)
{
    int v0;
    int v1;
    int t;
    if (D_003D08D8 == 1 && D_003D08D0 <= 0) {
        return 0;
    }
    v0 = *(int *)(*(int *)(a0 + 8) + 8);
    v1 = *(int *)v0;
    v0 = ((int (*)(int, int)) * (int *)(v1 + 0x24))(v0, 0);
    v1 = 0x4000 - v0;
    t = (unsigned int)v1 >> 31;
    v1 = v1 + t;
    v0 = v1 >> 1;
    return v0;
}
