/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/ps2rna.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    u8 pad[0x10];
    s32 h[8];
    u8 pad30[2];
    s8 n;
    u8 pad33[0x29];
    u8 b5C;
    u8 b5D;
} Rna_x0016CF38;
extern s32 D_003D08D8;
extern s32 D_003D08D0;
void func_00166BE0(s32);
void func_0016E3B8(Rna_x0016CF38 *a0, s32 a1)
{
    s32 n = a0->n;
    s32 i;

    if (D_003D08D8 == 1 && D_003D08D0 <= 0) {
        return;
    }
    a0->b5C = a1;
    if (a1 == 1) {
        return;
    }
    for (i = 0; i < n; i++) {
        func_00166BE0(a0->h[i]);
        a0->b5D = 1;
        a0->b5C = 0;
    }
}
