/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/dtx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00167170(s8 *);
void func_0016EF58();
s32 func_0016EF70();
extern s8 D_003C8640;
void func_00167540(void)
{
    s32 var_s1;
    s8 *var_s0;

    var_s1 = 0xF;
    func_0016EF58();
    var_s0 = &D_003C8640;
    do {
        if (*var_s0 == 1) {
            func_00167170(var_s0);
        }
        var_s1 -= 1;
        var_s0 += 0x44;
    } while (var_s1 >= 0);
    func_0016EF70();
}
