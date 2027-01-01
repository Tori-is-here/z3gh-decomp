/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_0015EFB0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern s32 D_004192B8;
s32 ADXERR_CallErrFunc1(s32 *);
s32 ADXT_GetNumSmplObuf(s32 arg0, s32 arg1)
{
    u32 temp_v0;
    u8 **temp_v0_2;

    if ((arg0 == 0) || (arg1 < 0)) {
        ADXERR_CallErrFunc1(&D_004192B8);
        return -1;
    }
    temp_v0_2 = *(u8 ***)((u8 *)((arg1 * 4) + arg0) + 0x18);
    if (temp_v0_2 != NULL) {
        temp_v0 = (*(u32(**)(u8 **, s32))((u8 *)(*temp_v0_2) + 0x24))(temp_v0_2, 1);
        return (s32)((temp_v0 >> 0x1F) + temp_v0) >> 1;
    }
    return 0;
}
