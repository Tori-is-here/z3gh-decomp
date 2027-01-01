/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_001619A0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

void func_00162E48(u8 *arg0, u8 *arg1, u8 *arg2)
{
    *(u16 *)((u8 *)arg0 + 0x28) = (u16) * (u16 *)((u8 *)arg1 + 0);
    *(u16 *)((u8 *)arg0 + 0x2A) = (u16) * (u16 *)((u8 *)arg2 + 0);
    *(u16 *)((u8 *)arg0 + 0x2C) = (u16) * (u16 *)((u8 *)arg1 + 2);
    *(u16 *)((u8 *)arg0 + 0x2E) = (u16) * (u16 *)((u8 *)arg2 + 2);
}
