/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg/kfiv_mpeg.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libmpeg/mpeg.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
#include "common.h"

s32 func_00107280(void *);
s32 func_00107C88(u8 *arg0)
{
    u8 *temp_s0;
    temp_s0 = *((u8 **)(((u8 *)arg0) + 0x40));
    *((s32 *)(((u8 *)temp_s0) + 0x878)) = 0;
    *((s32 *)(((u8 *)temp_s0) + 0)) = 0;
    *((s32 *)(((u8 *)temp_s0) + 4)) = 0;
    *((s32 *)(((u8 *)temp_s0) + 8)) = 0;
    *((s32 *)(((u8 *)arg0) + 8)) = 0;
    *((s32 *)(((u8 *)temp_s0) + 0xC0)) = 0;
    *((s32 *)(((u8 *)temp_s0) + 0x98)) = -1;
    func_00107280(temp_s0);
    *((s32 *)(((u8 *)temp_s0) + 0x858)) = (*((s32 *)(((u8 *)temp_s0) + 0x128)) = 0);
    *((s32 *)0x10002010) = ((*((s32 *)0x10002010)) & 0xFF7FFFFF) | 0x800000;
    return 1;
}
