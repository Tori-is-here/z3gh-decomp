/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libc_00126B70.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 write(s32, s32, s32);
extern s32 D_00587040;
volatile unsigned long _write_r(s32 *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    s32 temp_v0;
    unsigned long new_var;
    D_00587040 = 0;
    temp_v0 = write(arg1, arg2, arg3);
    new_var = -1;
    if ((temp_v0 == new_var) && (D_00587040 != 0)) {
        *arg0 = D_00587040;
    }
    if (1) {
    }
    return temp_v0;
}
