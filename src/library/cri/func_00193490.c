/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_0018FE38(void *, s32);
s32 func_00193518();
s32 func_00193588(void *, s32);
s32 func_001935E8(void *, s32);
void func_00193490(u8 *arg0)
{
    s32 temp_s0;

    if (func_00193518() != 1) {
        temp_s0 = *(s32 *)((u8 *)arg0 + 0x1C34);
        if ((func_0018FE38(arg0, temp_s0) == 1) && (func_001935E8(arg0, temp_s0) != 0)) {
            func_00193588(arg0, 1);
        }
    }
}
