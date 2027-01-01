/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00196F08();
s32 func_00196F68();
s32 func_00197070();
s32 func_001970C0();
s32 func_00197110();
s32 func_001971F0();
s32 func_0019E0E8();
s32 func_00196E10(u8 *arg0, s32 arg1)
{
    s32 temp_s1_2;
    s32 var_s3;
    s32 new_var;
    s32 var_v0;
    u8 *temp_s1;
    u8 *temp_s2;
    temp_s1 = *((u8 **)(((u8 *)arg0) + 0x1C70));
    var_v0 = func_0019E0E8(arg0, (u8 *)0x2F);
    temp_s2 = temp_s1 + 0x8C;
    if (var_v0 == 1) {
        goto block_14;
    }
    if (func_0019E0E8(arg0, 0x27) == 1) {
        goto block_3;
    }
    goto block_5;
block_3:
    return 0;

block_5:
    if ((*((s8 *)(((u8 *)temp_s2) + 0x58))) == 0) {
        goto block_7;
    }

    return *((s32 *)(((u8 *)temp_s1) + 0x164));
block_7:
    temp_s1_2 = *((s32 *)(((u8 *)temp_s2) + 0x18));

    new_var = func_00197070(arg0);
    var_s3 = 1;
    if (new_var != 0) {
        goto block_12;
    }
    if (func_001970C0(arg0, temp_s1_2) != 0) {
        goto block_13;
    }
    if (func_00197110(arg0, temp_s1_2, arg1) != 0) {
        goto block_13;
    }
    if (func_00196F08(arg0, temp_s1_2) != 0) {
        goto block_12;
    }
    var_s3 = func_001971F0(arg0, temp_s1_2) != 0;
block_12:
block_13:
    func_00196F68(arg0, temp_s2, var_s3);

    var_v0 = var_s3;
block_14:
    return var_v0;
}
