/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_001563B0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 ChangeThreadPriority(s32, s32);
s32 WakeupThread(s32);
s32 func_001585F0(s32);
extern volatile s32 D_003BC544;
extern volatile s64 D_003BC588;
extern volatile s64 D_003BC590;
void func_00159080(void)
{
    if (D_003BC590 == 0) {
        do {
            D_003BC588 = 1;
            ChangeThreadPriority(D_003BC544, 1);
            WakeupThread(D_003BC544);
            func_001585F0(D_003BC544);
        } while (D_003BC590 == 0);
    }
    D_003BC590 = 0;
    D_003BC588 = 0;
    D_003BC544 = 0;
}
