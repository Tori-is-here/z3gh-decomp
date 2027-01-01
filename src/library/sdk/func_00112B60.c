/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_00111C50.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 memcmp(s32 *, s32 *, s32);
extern s32 D_003A300C;
extern s32 *D_003A30E4;
extern s32 D_0042CCA8;
s32 func_00112B60(void)
{
    s32 var_s2;
    s32 *new_var;
    var_s2 = 0;
    new_var = &D_003A300C;
    if ((memcmp(&D_0042CCA8, new_var, 4) != 0) && (memcmp(&D_0042CCA8, D_003A30E4, 4) != 0)) {
        var_s2 = memcmp(new_var, D_003A30E4, 4) != 0;
    }
    return var_s2;
}
