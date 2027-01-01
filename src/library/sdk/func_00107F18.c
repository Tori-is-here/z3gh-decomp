/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg/kfiv_mpeg.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libmpeg/mpeg.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
#include "common.h"

s32 func_00107F18(u8 *arg0)
{
    u8 *temp_v0;
    u8 *temp_v0_2;
    u8 *temp_v0_3;
    u8 *temp_v0_4;
    u8 *temp_v0_5;
    u8 *temp_v0_6;
    u8 *temp_v1;

    temp_v1 = *(u8 **)((u8 *)arg0 + 0x40);
    temp_v0 = *(u8 **)((u8 *)temp_v1 + 0x1C8);
    if (temp_v0 != NULL) {
        *(s32 *)((u8 *)temp_v0 + 0x28) = 0;
    }
    temp_v0_2 = *(u8 **)((u8 *)temp_v1 + 0x1D8);
    if (temp_v0_2 != NULL) {
        *(s32 *)((u8 *)temp_v0_2 + 0x28) = 0;
    }
    temp_v0_3 = *(u8 **)((u8 *)temp_v1 + 0x1E8);
    if (temp_v0_3 != NULL) {
        *(s32 *)((u8 *)temp_v0_3 + 0x28) = 0;
    }
    temp_v0_4 = *(u8 **)((u8 *)temp_v1 + 0x1CC);
    if (temp_v0_4 != NULL) {
        *(s32 *)((u8 *)temp_v0_4 + 0x28) = 0;
    }
    temp_v0_5 = *(u8 **)((u8 *)temp_v1 + 0x1DC);
    if (temp_v0_5 != NULL) {
        *(s32 *)((u8 *)temp_v0_5 + 0x28) = 0;
    }
    temp_v0_6 = *(u8 **)((u8 *)temp_v1 + 0x1EC);
    if (temp_v0_6 != NULL) {
        *(s32 *)((u8 *)temp_v0_6 + 0x28) = 0;
    }
    return 1;
}
