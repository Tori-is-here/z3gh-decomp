/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_0015EFB0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 ADXERR_CallErrFunc1(s32 *);
extern s32 D_00419470;
void ADXT_SetWaitPlayStart(u8 *arg0, unsigned int arg1)
{
    if (arg0 == ((void *)0)) {
        ADXERR_CallErrFunc1(&D_00419470);
        return;
    }
    *((s8 *)(((u8 *)arg0) + 0x70)) = arg1;
}
