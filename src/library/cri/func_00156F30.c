/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_001554B8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

void func_00153988();
void func_001539A0();
void func_00156E68(s8 *);
extern s8 D_003B8910;
void func_00156F30(void)
{
    s8 *var_s0;
    s32 var_s1;
    var_s1 = 0xF;
    func_00153988();
    var_s0 = &D_003B8910;
    do {
        if (*var_s0 == 1) {
            func_00156E68(var_s0);
        }
        var_s1--;
        var_s0 += 0x44;
    } while (var_s1 >= 0);
    func_001539A0();
}
