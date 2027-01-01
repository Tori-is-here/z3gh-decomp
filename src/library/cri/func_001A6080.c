/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_001A6148(s32);
s32 memcmp(s32, s32 *, s32);
extern s32 D_0041F6C8;
extern s32 D_0041F738;
void func_001A6080(s32 arg0, s32 arg1, s32 *arg2, s32 *arg3)
{
    s32 var_s1;
    s32 var_s0;
    var_s0 = arg0;
    *arg3 = 0;
    *arg2 = 0;
    if (((var_s0 != 0) && (var_s1 = arg1 > 0)) && (arg1 > 0)) {
        var_s1 = arg1;
        do {
            if ((memcmp(var_s0, &D_0041F738, 1) == 0) && (memcmp(var_s0, &D_0041F6C8, 8) == 0)) {
                *arg2 = var_s0;
                arg1++;
                arg1--;
                *arg3 = func_001A6148(var_s0);
            }
            var_s1 = var_s1 - 1;
            var_s0 += 1;
        } while (var_s1 != 0);
    }
}
