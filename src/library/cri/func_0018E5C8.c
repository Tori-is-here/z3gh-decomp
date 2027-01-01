/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_0018FE38();
s32 func_001A0830();
s32 func_001A0848();
void func_0018E5C8(u8 *arg0)
{
    if ((func_001A0848(arg0, 7) != 1) && (func_0018FE38(arg0, *(s32 *)((u8 *)arg0 + 0x1DCC)) == 1)) {
        func_001A0830(arg0, 7, 1);
    }
}
