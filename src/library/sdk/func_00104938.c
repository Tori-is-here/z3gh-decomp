/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

void func_00104440(s32);
void func_00104938(s32 a0)
{
    if ((*(volatile u32 *)0x10002010 & 0x80004000) == 0x80000000) {
        func_00104440(a0);
    }
}
