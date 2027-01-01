/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

void func_0018EE78(u8 *arg0)
{
    s32 var_v0;
    u8 *var_a0;

    var_a0 = arg0;
    var_v0 = 2;
    do {
        var_v0 -= 1;
        *(s32 *)((u8 *)var_a0 + 0) = 0;
        *(s32 *)((u8 *)var_a0 + 4) = 0;
        *(s32 *)((u8 *)var_a0 + 8) = 0;
        *(s32 *)((u8 *)var_a0 + 0xC) = 0;
        var_a0 += 0x10;
    } while (var_v0 >= 0);
}
