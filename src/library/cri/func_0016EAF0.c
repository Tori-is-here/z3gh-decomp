/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/ps2rna.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_0016EAA0(void *, s32, s32);
extern s32 D_003D08D0;
extern s32 D_003D08D8;
void func_0016EAF0(u8 *arg0, s32 arg1)
{
    s32 var_a1;
    s32 var_s0;
    if ((D_003D08D8 != 1) || (D_003D08D0 > 0)) {
        var_s0 = 0;
        var_a1 = 0;
        if ((*((s32 *)(((u8 *)arg0) + 4))) > var_a1) {
            var_a1 = 0;
            do {
                var_s0 += 1;
                do {
                } while (0);
                func_0016EAA0(arg0, var_a1, arg1);
                var_a1 = var_s0;
            } while (var_s0 < (*((s32 *)(((u8 *)arg0) + 4))));
        }
        *((s32 *)(((u8 *)arg0) + 0x60)) = arg1;
    }
}
