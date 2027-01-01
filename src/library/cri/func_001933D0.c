/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_0018FE78();
s32 func_00193140();
void func_001933D0(s32 arg0, s32 *arg1)
{
    s32 var_a1;
    u8 *temp_s1;
    s32 new_var;
    u8 *temp_v0;
    temp_v0 = arg0 + 0x1C24;
    temp_s1 = *((u8 **)(((u8 *)temp_v0) + 8));
    new_var = func_0018FE78(arg0, *((s32 *)(((u8 *)temp_v0) + 0x10)));
    do {
        var_a1 = 0;
        if (new_var == 1) {
            func_00193140(arg0, *((s32 *)(((u8 *)temp_s1) + 0x30)));
            var_a1 = 1;
        }
    } while (0);
    if (arg1 != ((void *)0)) {
        *arg1 = var_a1;
    }
}
