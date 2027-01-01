/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libc_001246A0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 _free_r(s32, s32);
s32 __malloc_lock(s32);
s32 __malloc_unlock(s32);
extern s32 D_003A6648;
void free_00124B28(s32 arg0)
{
    __malloc_lock(D_003A6648);
    _free_r(D_003A6648, arg0);
    __malloc_unlock(D_003A6648);
}
