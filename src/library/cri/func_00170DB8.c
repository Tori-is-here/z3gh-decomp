/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sj.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_0016EF58();
s32 func_0016EF70();
void func_00170DB8(s32 arg0, u8 *arg1)
{
    u8 *var_s0;
    s32 var_s1;
    u8 **temp_a0;

    var_s0 = arg1;
    if (var_s0 == NULL) {
    loop_1:
        goto loop_1;
    }
    var_s1 = *(s32 *)var_s0;
    func_0016EF58();
    if (var_s1 > 0) {
        do {
            if (*(s8 *)((u8 *)var_s0 + 0x10) == 0) {
                temp_a0 = *(u8 ***)((u8 *)(*(u8 **)((u8 *)var_s0 + 0x14)) + 4);
                (*(s32(**)(u8 **, s32, u8 *))((u8 *)(*temp_a0) + 0x20))(temp_a0, 1, var_s0 + 0x18);
            }
            var_s1 -= 1;
            var_s0 += 0x10;
        } while (var_s1 != 0);
    }
    func_0016EF70();
}
