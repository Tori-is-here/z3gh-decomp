/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00191D58(void *, s32);
s32 func_00193B70(s32);
void func_00193B20(u8 *arg0)
{
    if (func_00193B70(**(s32 **)((u8 *)arg0 + 0x1C2C)) != 0) {
        func_00191D58(arg0, 0xFF000D0A);
    }
}
