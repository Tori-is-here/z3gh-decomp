/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_0015EFB0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00159E40(s32);
s16 func_00159EB8(s32);
extern s32 D_00419108;
s32 ADXERR_CallErrFunc1(s32 *);
void ADXT_SetOutBalance(u8 *arg0)
{
    if (arg0 == NULL) {
        ADXERR_CallErrFunc1(&D_00419108);
        return;
    }
    func_00159E40(*(s32 *)((u8 *)arg0 + 0xC));
    *(s16 *)((u8 *)arg0 + 0x46) = func_00159EB8(*(s32 *)((u8 *)arg0 + 0xC));
}
