/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_001554B8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern s32 D_004181B0;
s32 ADXERR_CallErrFunc1(s32 *);
void ADXF_SetReqRdSct(u8 *arg0, s32 arg1)
{
    if (*(s8 *)((u8 *)arg0 + 1) == 2) {
        ADXERR_CallErrFunc1(&D_004181B0);
        return;
    }
    *(s32 *)((u8 *)arg0 + 0x2C) = arg1;
}
