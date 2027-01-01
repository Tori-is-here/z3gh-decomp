/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_0014E8F8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern void (*D_003B7660)(int);
void func_001500D0(int *a0)
{
    if (a0[0x30]) {
        D_003B7660(a0[0x30]);
    }
}
