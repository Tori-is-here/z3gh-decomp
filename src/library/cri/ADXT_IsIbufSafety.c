/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_0015EFB0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 ADXERR_CallErrFunc1(s32 *);
extern s32 D_00419320;
s32 ADXT_IsIbufSafety(u8 *arg0)
{
    u8 **temp_v1;
    int new_var;
    new_var = 0;
    if (arg0 == ((void *)0)) {
        ADXERR_CallErrFunc1(&D_00419320);
        return -1;
    }
    temp_v1 = *((u8 ***)(((u8 *)arg0) + 0x14));
    if (temp_v1 != ((void *)0)) {
        return ((float)((*((s32(**)(u8 **, s32))(((u8 *)(*temp_v1)) + 0x24)))(temp_v1, (float)1) <
                        ((*((s16 *)(((u8 *)arg0) + 0x3E))) << 0xB))) == new_var;
    }
    return 0;
}
