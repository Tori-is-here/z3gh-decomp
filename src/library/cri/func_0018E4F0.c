/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_0019E0E8();
void func_0018E4F0(u8 *arg0, s32 arg1)
{
    s32 (*temp_v0)(u8 *, s32);

    if (func_0019E0E8(arg0, 6) != 0) {
        temp_v0 = *(s32(**)(u8 *, s32))((u8 *)(*(u8 **)((u8 *)arg0 + 0x1DC4)) + 0x14);
        if (temp_v0 != NULL) {
            temp_v0(arg0, arg1);
        }
    }
}
