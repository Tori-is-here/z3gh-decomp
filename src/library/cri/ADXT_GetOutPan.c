/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_0015EFB0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 ADXERR_CallErrFunc1(s32 *);
extern s32 D_004190D8;
s16 ADXT_GetOutPan(s32 arg0, s32 arg1)
{
    if (arg0 == 0) {
        ADXERR_CallErrFunc1(&D_004190D8);
        return 0;
    }
    return *(s16 *)((u8 *)((arg1 * 2) + arg0) + 0x42);
}
