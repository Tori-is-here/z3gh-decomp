/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_001563B0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 ChangeThreadPriority(s32, s32);
s32 WakeupThread(s32);
s32 func_001585F0(s32);
extern volatile s32 D_003BC550;
extern volatile s64 D_003BC5A8;
extern volatile s64 D_003BC5B0;
void func_00158E10(void)
{
    if (D_003BC5B0 == 0) {
        do {
            D_003BC5A8 = 1;
            ChangeThreadPriority(D_003BC550, 1);
            WakeupThread(D_003BC550);
            func_001585F0(D_003BC550);
        } while (D_003BC5B0 == 0);
    }
    D_003BC5B0 = 0;
    D_003BC5A8 = 0;
    D_003BC550 = 0;
}
