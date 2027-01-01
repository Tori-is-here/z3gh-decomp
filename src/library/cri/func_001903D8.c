/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00190488(s32);
s32 func_001904E8(s32, s32, s32);
s32 func_001904F0(s32, s32, s32);
s32 func_00190A20(s32, s32, s32);
s32 func_00190CC0(s32, s32, s32);
s32 func_00190EB8(s32, s32, s32);
void func_001903D8(s32 arg0, s32 arg1, s32 arg2)
{
    func_00190488(arg2);
    if (func_001904E8(arg0, arg1, arg2) != 0) {
        goto block_5;
    }
    if (func_001904F0(arg0, arg1, arg2) != 0) {
        goto block_5;
    }
    if (func_00190EB8(arg0, arg1, arg2) != 0) {
        goto block_5;
    }
    if (func_00190A20(arg0, arg1, arg2) != 0) {
        goto block_5;
    }
    func_00190CC0(arg0, arg1, arg2);
block_5:
    return;
}
