/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_00113B88.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 memset(s32 *, s32, s32);
extern s32 D_003A46E8;
extern s32 D_003A46EC;
extern s32 D_00430388;
void func_001162F0(void)
{
    D_003A46E8 = 0;
    D_003A46EC = 0;
    memset(&D_00430388, 0, 0x200);
}
