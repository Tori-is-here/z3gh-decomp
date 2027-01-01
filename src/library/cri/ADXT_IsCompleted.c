/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_0015EFB0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern s32 D_00419350;
s32 ADXERR_CallErrFunc1(s32 *);
s32 ADXT_IsCompleted(u8 *arg0)
{
    if (arg0 == NULL) {
        ADXERR_CallErrFunc1(&D_00419350);
        return -1;
    }
    return *(s8 *)((u8 *)arg0 + 1) == 5;
}
