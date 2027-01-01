/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00192010(void *);
s32 func_00192028(void *);
s32 func_00198A28(s32, s32);
s32 func_001989D8(s32 arg0, s32 arg1)
{
    u8 sp[8];
    s32 temp_s0;

    func_00192010(sp);
    temp_s0 = func_00198A28(arg0, arg1);
    func_00192028(sp);
    return temp_s0;
}
