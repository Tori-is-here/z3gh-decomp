/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_0015EFB0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_0015B120(s32);
extern s32 D_00419568;
s32 ADXERR_CallErrFunc1(s32 *);
void ADXT_SetKeyString(u8 *arg0)
{
    if (arg0 == NULL) {
        ADXERR_CallErrFunc1(&D_00419568);
        return;
    }
    func_0015B120(*(s32 *)((u8 *)arg0 + 4));
}
