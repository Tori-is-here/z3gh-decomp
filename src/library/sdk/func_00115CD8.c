/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_00113B88.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00115BE0(s32, s32, s32, s32);
s32 disable_interrupts();
s32 enable_interrupts();
s32 func_00115CD8(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    s32 temp_s0;
    s32 temp_s4;

    temp_s4 = disable_interrupts();
    temp_s0 = func_00115BE0(arg0, arg1, arg2, arg3);
    if (temp_s4 != 0) {
        enable_interrupts();
    }
    return temp_s0;
}
