/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00194A40(void *, s32);
s32 func_00198E80(void *);
s32 func_00198EA0();
s32 func_0019DF20(void *, s32, s32);
void func_00194998(u8 *arg0)
{
    s32 temp_v0;
    u8 *new_var;
    temp_v0 = func_00198EA0();
    new_var = arg0 + 0x94C;
    if ((temp_v0 == (-1)) ||
        (((func_00198E80(arg0) != 0) && (temp_v0 == 1)) && ((*((s32 *)(((u8 *)new_var) + 0x18))) != 0))) {
        func_00194A40(arg0, 1);
        if ((*((s32 *)(((u8 *)arg0) + 0x94C))) == 0) {
            func_0019DF20(arg0, 5, 0);
        }
    }
}
