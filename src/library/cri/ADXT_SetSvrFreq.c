/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_0015EFB0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern s32 D_004191C8;
extern s32 D_003C7968;
s32 ADXERR_CallErrFunc1(s32 *);
void ADXT_SetSvrFreq(u8 *arg0, s32 arg1)
{
    if (arg0 == NULL) {
        ADXERR_CallErrFunc1(&D_004191C8);
        return;
    }
    *(s32 *)((u8 *)arg0 + 0x38) = arg1;
    D_003C7968 = arg1;
}
