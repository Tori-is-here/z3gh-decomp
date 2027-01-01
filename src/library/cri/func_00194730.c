/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_0018FE18();
s32 func_0018FE38();
s32 func_001947E0();
s32 func_00194970();
void func_00194730(s32 arg0)
{
    s32 temp_s0;
    s32 temp_s2;
    u8 *temp_v0;

    temp_v0 = arg0 + 0x1C68;
    temp_s2 = *(s32 *)((u8 *)temp_v0 + 0x14);
    temp_s0 = *(s32 *)((u8 *)temp_v0 + 0x10);
    if ((func_0018FE38(arg0, temp_s2) != 1) && (func_0018FE38(arg0, temp_s0) == 1) &&
        (func_001947E0(arg0) != 0)) {
        func_0018FE18(arg0, temp_s2, 1);
        func_00194970(arg0);
    }
}
