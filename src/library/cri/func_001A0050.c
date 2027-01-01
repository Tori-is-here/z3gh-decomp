/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

void func_001A0050(u8 *arg0)
{
    unsigned long new_var2;
    u8 *new_var;
    unsigned int new_var3;
    new_var2 = 1U;
    *((s32 *)(((u8 *)arg0) + 0x18)) = 0;
    new_var = (u8 *)arg0;
    *((u64 *)(new_var + 8)) = (u64)((-new_var2) >> 1);
    new_var3 = 0x10;
    *((s64 *)(new_var + 0)) = 0;
    do {
    } while (0);
    *((s64 *)(((u8 *)arg0) + new_var3)) = 0;
}
