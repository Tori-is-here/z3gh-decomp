/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00153988();
s32 func_001539A0();
s32 memset(s32, s32, s32);
void func_0014FB80(s32 arg0)
{
    if (arg0 != 0) {
        func_00153988();
        memset(arg0, 0, 0x30);
        func_001539A0();
    }
}
