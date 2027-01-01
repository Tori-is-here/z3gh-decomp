/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_001563B0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_0016B218(s32);
extern s32 D_00418350;
s32 ADXERR_CallErrFunc1(s32 *);
s32 ADXT_GetNumFiles(u8 *arg0)
{
    if (arg0 == NULL) {
        ADXERR_CallErrFunc1(&D_00418350);
        return -1;
    }
    return func_0016B218(*(s32 *)((u8 *)arg0 + 0x94));
}
