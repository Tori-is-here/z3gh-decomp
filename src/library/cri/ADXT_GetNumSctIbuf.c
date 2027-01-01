/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_0015EFB0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 ADXERR_CallErrFunc1(s32 *);
extern s32 D_00419288;
s32 ADXT_GetNumSctIbuf(u8 *arg0)
{
    s32 new_var;
    s32 temp_v0;
    u8 **temp_v1;
    if (arg0 == ((void *)0)) {
        ADXERR_CallErrFunc1(&D_00419288);
        return -1;
    }
    temp_v1 = *((u8 ***)(((u8 *)arg0) + 0x14));
    if (temp_v1 != ((void *)0)) {
        temp_v0 = (*((s32(**)(u8 **, s32))(((u8 *)(*temp_v1)) + 0x24)))(temp_v1, 1);
        new_var = (s32)((temp_v0 < 0) ? (temp_v0 + 0x7FF) : (temp_v0));
        return new_var >> 0xB;
    }
    return 0;
}
