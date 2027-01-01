/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_001554B8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern s32 D_00418108;
s32 ADXERR_CallErrFunc1(s32 *);
s32 ADXF_GetNumReadSct(u8 *arg0)
{
    if (arg0 == NULL) {
        ADXERR_CallErrFunc1(&D_00418108);
        return -3;
    }
    return *(s32 *)((u8 *)arg0 + 0x20);
}
