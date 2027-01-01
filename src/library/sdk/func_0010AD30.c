/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_0010AD30.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

int func_0010AD30(void)
{
    int s;

    __asm__ volatile(".set noreorder\n\tmfc0 %0, $12\n\txori %0, %0, 1\n\t.set reorder" : "=r"(s));
    return s & 1;
}
