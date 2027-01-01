/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_001563B0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 ChangeThreadPriority(s32, s32);
s32 WakeupThread(s32);
s32 func_001585F0(s32);
extern volatile s32 D_003BC540;
extern volatile s64 D_003BC578;
extern volatile s64 D_003BC580;
void func_00158FB0(void)
{
    if (D_003BC580 == 0) {
        do {
            D_003BC578 = 1;
            ChangeThreadPriority(D_003BC540, 1);
            WakeupThread(D_003BC540);
            func_001585F0(D_003BC540);
        } while (D_003BC580 == 0);
    }
    D_003BC580 = 0;
    D_003BC578 = 0;
    D_003BC540 = 0;
}
