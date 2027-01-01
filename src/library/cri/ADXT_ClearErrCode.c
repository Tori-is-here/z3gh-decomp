/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_0015EFB0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 ADXERR_CallErrFunc1(s32 *);
extern s32 D_004193B0;
void ADXT_ClearErrCode(u8 *arg0)
{
    u8 *new_var2;
    s32 *new_var;
    new_var2 = arg0;
    if (arg0 == ((void *)0)) {
        ADXERR_CallErrFunc1(&D_004193B0);
        return;
    }
    *((s16 *)(((u8 *)arg0) + 0x60)) = 0;
    *(new_var = (s32 *)(((u8 *)new_var2) + 0x64)) = 0;
    *((s16 *)(((u8 *)arg0) + 0x68)) = 0;
    *((s16 *)(((u8 *)arg0) + 0x6A)) = 0;
}
