/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_0018F680();
s32 func_0018FE98();
s32 func_00191D58();
s32 func_00194F28(u8 *arg0)
{
    s32 temp_s1;
    s32 temp_s2;

    temp_s2 = *(s32 *)((u8 *)arg0 + 0x1C78);
    temp_s1 = func_0018F680(arg0, temp_s2);
    if ((temp_s1 - func_0018FE98(arg0, temp_s2)) < *(s32 *)((u8 *)arg0 + 0x28)) {
        return func_00191D58(arg0, 0xFF000F1C);
    }
    return 0;
}
