/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00192010(void *);
s32 func_00192028(void *);
void func_0018F618(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    u8 *new_var;
    u8 sp[8];
    u8 *temp_s0;
    u8 *new_var2;
    temp_s0 = arg0 + (arg1 * 0x74);
    func_00192010(sp);
    new_var2 = temp_s0 + 0x12A8;
    *((s32 *)(((u8 *)temp_s0) + 0x12A8)) = arg2;
    *((s32 *)(((u8 *)(new_var = new_var2)) + 4)) = arg3;
    func_00192028(sp);
}
