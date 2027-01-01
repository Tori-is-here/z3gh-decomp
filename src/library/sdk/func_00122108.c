/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libc.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00122108(s32 arg0)
{
    s32 var_v0;
    int new_var;
    new_var = arg0 < 0;
    var_v0 = arg0;
    if (new_var) {
        var_v0 = -var_v0;
    }
    return var_v0;
}
