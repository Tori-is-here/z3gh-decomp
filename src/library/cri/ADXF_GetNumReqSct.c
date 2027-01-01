/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_001554B8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern s32 D_004180D8;
s32 ADXERR_CallErrFunc1(s32 *);
s32 ADXF_GetNumReqSct(u8 *arg0, s32 *arg1)
{
    if (arg0 == NULL) {
        ADXERR_CallErrFunc1(&D_004180D8);
        *arg1 = 0;
        return -3;
    }
    *arg1 = *(s32 *)((u8 *)arg0 + 0x18);
    return *(s32 *)((u8 *)arg0 + 0x1C);
}
