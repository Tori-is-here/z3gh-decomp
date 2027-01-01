/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_0015EFB0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 ADXERR_CallErrFunc1(s32 *);
s32 func_0015E928(s32, s32, s32);
extern s32 D_00419258;
void ADXT_SetReloadSct(u8 *arg0, int arg1)
{
    s32 temp_v0;
    if (arg0 == ((void *)0)) {
        ADXERR_CallErrFunc1(&D_00419258);
        return;
    }
    temp_v0 = *((s32 *)(8 + ((u8 *)arg0)));
    *((s16 *)(((u8 *)arg0) + 0x3E)) = arg1;
    if (temp_v0 != 0) {
        func_0015E928(*((s32 *)(((u8 *)arg0) + 8)), ((s32)(arg1 << 0x10)) >> 5,
                      (*((s16 *)(((u8 *)arg0) + 0x3C))) << 0xB);
    }
}
