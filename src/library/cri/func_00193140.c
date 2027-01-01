/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_0018FE58();
s32 func_0019A528();
void func_00193140(s32 arg0, s32 arg1)
{
    u8 *temp_s1;

    temp_s1 = arg0 + 0x1C24;
    func_0018FE58(arg0, *(s32 *)((u8 *)temp_s1 + 0x18), 1);
    func_0018FE58(arg0, *(s32 *)((u8 *)temp_s1 + 0x14), 1);
    func_0018FE58(arg0, *(s32 *)((u8 *)temp_s1 + 0x1C), 1);
    func_0019A528(arg0, arg1);
}
