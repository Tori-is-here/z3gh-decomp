/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_0010BE70.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_0010C048(void *, void *, s32, s32, s32);
void func_0010CD60();
s32 func_0010CE58(s32 a0, s32 a1, s32 a2, s32 a3)
{
    s32 buf[4];
    buf[0] = a0;
    return func_0010C048(func_0010CD60, buf, a1, a2, a3);
}
