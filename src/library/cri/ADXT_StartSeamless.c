/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_001563B0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 ADXERR_CallErrFunc1(s32 *);
s32 func_00153988();
s32 func_001539A0();
s32 func_0015F888(void *, s32);
s32 func_0015FAD0();
s32 func_00160FF0(void *, s32);
s32 func_0016B058(s32);
s32 func_0016B4A0(s32, s32);
extern s32 D_004182C0;
void ADXT_StartSeamless(u8 *arg0)
{
    s32 temp_s1;
    u8 **temp_a0;

    temp_s1 = *(s32 *)((u8 *)arg0 + 0x94);
    if (arg0 == NULL) {
        ADXERR_CallErrFunc1(&D_004182C0);
        return;
    }
    func_0015FAD0();
    func_00153988();
    func_0015F888(arg0, *(s32 *)((u8 *)arg0 + 0x10));
    temp_a0 = *(u8 ***)((u8 *)arg0 + 0x14);
    (*(s32(**)(u8 **))((u8 *)(*temp_a0) + 0x14))(temp_a0);
    *(s8 *)((u8 *)arg0 + 2) = 4;
    func_0016B4A0(temp_s1, *(s16 *)((u8 *)arg0 + 0x3E) << 0xB);
    func_001539A0();
    func_0016B058(temp_s1);
    func_00160FF0(arg0, 1);
}
