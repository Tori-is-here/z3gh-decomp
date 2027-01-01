/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_0019DF20();
s32 func_0019E0E8();
s32 func_001A0848();
void func_00193648(u8 *arg0)
{
    u8 *temp_s1;

    temp_s1 = *(u8 **)((u8 *)arg0 + 0x1C2C);
    if ((func_0019E0E8(arg0, (u8 *)6) == 1) && (*(s32 *)((u8 *)temp_s1 + 8) == 0) &&
        (func_001A0848(arg0, 6) != 0)) {
        func_0019DF20(arg0, 6, 0);
    }
    if ((func_0019E0E8(arg0, 5) == 1) && (*(s32 *)((u8 *)temp_s1 + 4) == 0) &&
        (func_001A0848(arg0, 7) != 0)) {
        func_0019DF20(arg0, 5, 0);
    }
}
