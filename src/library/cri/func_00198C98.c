/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00191D58(void *, s32);
s32 func_00191F78();
void *func_00198DE0(void *, s32);
void func_00198C98(u8 *arg0, s32 arg1)
{
    u8 *temp_v0;

    if (func_00191F78() != 0) {
        func_00191D58(NULL, 0xFF000188);
        return;
    }
    temp_v0 = func_00198DE0(arg0, arg1);
    if (temp_v0 == NULL) {
        func_00191D58(arg0, 0xFF000F30);
    } else {
        *(s32 *)((u8 *)temp_v0 + 4) = (s32)(*(s32 *)((u8 *)temp_v0 + 4) + 1);
    }
    *(s32 *)((u8 *)arg0 + 0x978) = (s32)(*(s32 *)((u8 *)arg0 + 0x978) + 1);
}
