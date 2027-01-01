/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00182BC8();
s32 func_00199EC0();
extern s32 D_0041EE10;
void func_00197C28(u8 *arg0, u8 *arg1)
{
    s32 temp_a2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 new_var;
    u8 *temp_a1;
    u8 *temp_s1;
    temp_s1 = arg0 + 0xCC0;
    temp_a1 = arg1 + 0xC;
    do {
        *((s32 *)(((u8 *)arg1) + 0x3C)) = (s32)(*((s32 *)(((u8 *)temp_a1) + 0x28)));
        temp_a2 = *((s32 *)(((u8 *)arg0) + 0xDFC));
        new_var =
            (s32)(((*((s32 *)(((u8 *)temp_a1) + 0x24))) - temp_a2) + (*((s32 *)(((u8 *)temp_s1) + 0x158))));
        *((s32 *)(((u8 *)arg1) + 0x38)) = new_var;
        ;
        *((s32 *)(((u8 *)arg1) + 0x4C)) = *((s32 *)(((u8 *)temp_a1) + 0x24));
    } while (0);
    *((s32 *)(((u8 *)arg1) + 0x50)) =
        (s32)((*((s32 *)(((u8 *)temp_a1) + 0x24))) + (*((s32 *)(((u8 *)temp_s1) + 0x158))));
    if (func_00199EC0(arg0, temp_a1, temp_a2) != 0) {
        temp_v0 =
            func_00182BC8(*((s32 *)(((u8 *)arg1) + 0x3C)),
                          ((*((s32 *)(((u8 *)arg1) + 0xD8))) - (*((s32 *)(((u8 *)temp_s1) + 0x154)))) * 0x3E8,
                          *((s32 *)(((u8 *)&D_0041EE10) + ((*((s32 *)(((u8 *)arg1) + 0x68))) * 4))));
        *((s32 *)(((u8 *)arg1) + 0x4C)) = temp_v0;
        *((s32 *)(((u8 *)arg1) + 0x50)) = (temp_v0_2 = temp_v0 + (*((s32 *)(((u8 *)temp_s1) + 0x158))));
        *((s32 *)(((u8 *)arg1) + 0x38)) = temp_v0_2;
    }
    temp_v1_2 = *((s32 *)(((u8 *)arg1) + 0x38));
    if ((*((s32 *)(((u8 *)temp_s1) + 0x278))) < temp_v1_2) {
        *((s32 *)(((u8 *)temp_s1) + 0x278)) = temp_v1_2;
        *((s32 *)(((u8 *)temp_s1) + 0x27C)) = (s32)(*((s32 *)(((u8 *)arg1) + 0x3C)));
    }
}
