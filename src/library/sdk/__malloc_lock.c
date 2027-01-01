/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libc_00125590.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 GetThreadId();
s32 WaitSema(s32);
extern s32 D_003A3750;
extern s32 D_003A6AB0;
extern s32 D_003A6AB4;
void __malloc_lock(void)
{
    s32 temp_v0;

    temp_v0 = GetThreadId();
    if (D_003A6AB0 == temp_v0) {
        D_003A6AB4 += 1;
        return;
    }
    WaitSema(D_003A3750);
    D_003A6AB0 = temp_v0;
    D_003A6AB4 += 1;
}
