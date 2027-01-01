/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libc_001246A0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 __malloc_lock(s32);
s32 __malloc_unlock(s32);
s32 func_00124908(s32, s32, s32);
extern s32 D_003A6648;
s32 calloc_001248A0(s32 arg0, s32 arg1)
{
    s32 temp_s1;

    __malloc_lock(D_003A6648);
    temp_s1 = func_00124908(D_003A6648, arg0, arg1);
    __malloc_unlock(D_003A6648);
    return temp_s1;
}
