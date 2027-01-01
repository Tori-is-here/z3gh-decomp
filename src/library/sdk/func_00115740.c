/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_00113B88.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_001156F0(s32, s32);
s32 disable_interrupts();
s32 enable_interrupts();
s32 func_00115740(s32 arg0, s32 arg1)
{
    s32 temp_s0;
    s32 temp_s2;

    temp_s2 = disable_interrupts();
    temp_s0 = func_001156F0(arg0, arg1);
    if (temp_s2 != 0) {
        enable_interrupts();
    }
    return temp_s0;
}
