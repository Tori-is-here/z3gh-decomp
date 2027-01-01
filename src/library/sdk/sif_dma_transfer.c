/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libsdr.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 sceSifDmaStat(s32);
s32 sceSifSetDma(s32 *, s32);
extern s32 D_004308C0;
s32 sif_dma_transfer(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    s32 temp_v0;

    if ((arg3 == 0) || (*(s32 *)((u8 *)(&D_004308C0) + 0) = arg0, *(s32 *)((u8 *)(&D_004308C0) + 4) = arg1,
                        *(s32 *)((u8 *)(&D_004308C0) + 8) = arg2, *(s32 *)((u8 *)(&D_004308C0) + 0xC) = 0,
                        temp_v0 = sceSifSetDma(&D_004308C0, 1), (temp_v0 == 0))) {
        return -1;
    }
    if (arg3 == 1) {
        do {

        } while (sceSifDmaStat(temp_v0) >= 0);
    }
    return 0;
}
