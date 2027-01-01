/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_001946A8();
s32 func_00194718();
s32 func_00194730();
s32 func_00194998();
s32 func_00194A60();
s32 func_0019E0E8();
s32 func_00194628(s32 arg0)
{
    s32 temp_s0;
    s32 var_v0;

    var_v0 = func_0019E0E8(arg0, 5);
    if (var_v0 != 0) {
        if (func_00194718(arg0) == 1) {
            return 0;
        }
        func_001946A8(arg0);
        temp_s0 = func_00194A60(arg0);
        func_00194730(arg0);
        func_00194998(arg0);
        var_v0 = temp_s0;
        /* Duplicate return node #4. Try simplifying control flow for better match */
        return var_v0;
    }
    return var_v0;
}
