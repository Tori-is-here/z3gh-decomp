/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_0015EFB0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 ADXERR_CallErrFunc1(s32 *);
s32 func_00159E10(s32, s32);
s32 func_0015B398(s32);
extern s32 D_00419168;
void adxt_set_out_vol(u8 *arg0, int arg1)
{
    s32 temp_s0;
    if (arg0 == ((void *)0)) {
        ADXERR_CallErrFunc1(&D_00419168);
        return;
    }
    *((s16 *)(((u8 *)arg0) + 0x40)) = arg1;
    temp_s0 = *((s32 *)(((u8 *)arg0) + 0xC));
    func_00159E10(temp_s0, (*((s16 *)(((u8 *)arg0) + 0x40))) + func_0015B398(*((s32 *)(((u8 *)arg0) + 4))));
}
