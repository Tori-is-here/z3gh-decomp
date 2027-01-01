/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg_00104BE8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00104728();
s32 func_00106898();
s32 func_00106AA0();
void func_00106300(u8 *arg0)
{
    s32 temp_a0;
    s32 temp_s1;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_a0;
    s32 var_a1;
    temp_s1 = func_00104728(arg0, (u8 *)0xA);
    *((s32 *)(((u8 *)arg0) + 0x160)) = func_00104728(arg0, 3);
    func_00104728(arg0, 0x10);
    if (((u32)((*((s32 *)(((u8 *)arg0) + 0x160))) - 2)) >= 2U) {
        goto block_2;
    }
    *((s32 *)(((u8 *)arg0) + 0x164)) = func_00104728(arg0, 1);
    *((s32 *)(((u8 *)arg0) + 0x168)) = func_00104728(arg0, 3);
block_2:
    if ((*((s32 *)(((u8 *)arg0) + 0x160))) != 3) {
        goto block_7;
    }

    *((s32 *)(((u8 *)arg0) + 0x16C)) = func_00104728(arg0, 1);
    *((s32 *)(((u8 *)arg0) + 0x170)) = func_00104728(arg0, 3);
    do {
    } while (0);
    goto block_6;
block_5:
    func_00106AA0(arg0, 8);

block_6:
block_7:
    if (func_00104728(arg0, 1) != 0) {
        goto block_5;
    }

    func_00106898(arg0);
    var_a1 = 0;
    var_a0 = 0;
    if ((*((s32 *)(((u8 *)arg0) + 0x160))) == 3) {
        goto block_13;
    }
    if (temp_s1 == 0) {
        goto block_13;
    }
    if (temp_s1 >= 0) {
        goto block_12;
    }
    var_a1 = (*((s32 *)(((u8 *)arg0) + 0x864))) == 0;
block_12:
    *((s32 *)(((u8 *)arg0) + 0x864)) = 0;

    var_a0 = temp_s1;
block_13:
    temp_v1 = (*((s32 *)(((u8 *)arg0) + 0x85C))) + temp_s1;

    *((s32 *)(((u8 *)arg0) + 0x1BC)) = temp_v1;
    if (var_a1 == 0) {
        goto block_16;
    }
    if (var_a0 < temp_s1) {
        goto block_16;
    }
    *((s32 *)(((u8 *)arg0) + 0x1BC)) = (s32)(temp_v1 + 0x400);
block_16:
    temp_v0 = *((s32 *)(((u8 *)arg0) + 0x860));

    temp_a0 = *((s32 *)(((u8 *)arg0) + 0x1BC));
    *((s32 *)(((u8 *)arg0) + 0x860)) =
        (s32)((temp_v0 < temp_a0) ? (temp_a0) : (*((s32 *)(((u8 *)arg0) + 0x860))));
    return;
}
