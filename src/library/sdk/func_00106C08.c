/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg_00104BE8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

void func_00106A68(s32);
void func_00106AA0(s32, s32);
void func_00106C08(s32 a0)
{
    s32 n;
    func_00106A68(a0);
    n = -(*(volatile u32 *)0x10002020 & 7) & 7;
    if (n != 0) {
        func_00106AA0(a0, n);
    }
}
