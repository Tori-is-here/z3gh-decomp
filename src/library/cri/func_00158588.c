/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_001563B0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 ReferThreadStatus(s32 id, s32 *status);
s32 WakeupThread(s32 id);
void func_00158588(s32 a0)
{
    s32 status[12];

    if (a0 == 0) {
        return;
    }
    ReferThreadStatus(a0, status);
    if (status[0] == 4 || status[0] == 12) {
        WakeupThread(a0);
    }
}
