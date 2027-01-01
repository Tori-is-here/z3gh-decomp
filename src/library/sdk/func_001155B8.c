/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_00113B88.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 disable_interrupts();
s32 enable_interrupts();
s32 func_00115548();
s32 func_001155B8(void)
{
    s32 temp_s0;
    s32 temp_s1;

    temp_s0 = disable_interrupts();
    temp_s1 = func_00115548();
    if (temp_s0 != 0) {
        enable_interrupts();
    }
    return temp_s1;
}
