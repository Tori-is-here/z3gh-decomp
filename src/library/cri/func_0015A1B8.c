/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_001563B0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00151C68(s32);
s32 memset(s32 *, s32, s32);
s32 func_00153988();
s32 func_001539A0();
void func_0015A1B8(u8 *arg0)
{
    s32 temp_v0;

    if (arg0 != NULL) {
        temp_v0 = *(s32 *)((u8 *)arg0 + 4);
        if (temp_v0 != 0) {
            *(s32 *)((u8 *)arg0 + 4) = 0;
            func_00151C68(temp_v0);
        }
        func_00153988();
        memset(arg0, 0, 0xA8);
        func_001539A0();
    }
}
