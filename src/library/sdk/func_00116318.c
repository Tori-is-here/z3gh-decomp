/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_00113B88.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 disable_interrupts();
s32 enable_interrupts();
s32 memset(s32, s32, s32);
extern s32 D_003A46E8;
extern s32 D_003A46EC;
s32 func_00116318(s32 arg0, s32 arg1)
{
    s32 temp_s2;
    s32 new_var;
    s32 temp_s3;
    new_var = disable_interrupts();
    temp_s3 = D_003A46E8;
    temp_s2 = new_var;
    D_003A46E8 = arg0;
    D_003A46EC = arg1;
    memset(arg0, 0, arg1 * 0x10);
    if (temp_s2 != 0) {
        enable_interrupts();
    }
    return temp_s3;
}
