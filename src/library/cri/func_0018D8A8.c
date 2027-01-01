/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 ADXT_SetSvrFreq();
s32 func_0019E0E8();
void func_0018D8A8(u8 *arg0)
{
    s32 *temp_s1;
    s32 temp_s0;
    s32 temp_v0;

    temp_s1 = *(s32 **)((u8 *)arg0 + 0x1CB4);
    temp_s0 = *(s32 *)((u8 *)temp_s1 + 0);
    temp_v0 = func_0019E0E8(arg0, 0x1B);
    if (*(s32 *)((u8 *)temp_s1 + 0x44) != temp_v0) {
        *(s32 *)((u8 *)temp_s1 + 0x44) = temp_v0;
        ADXT_SetSvrFreq(temp_s0, temp_v0);
    }
}
