/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_0010AD30.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 _iEnableIntc();
void func_0010AEE0(void)
{
    _iEnableIntc();
    __asm__ __volatile__("sync.l");
}
