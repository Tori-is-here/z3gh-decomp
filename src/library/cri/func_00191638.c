/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00191A28();
extern s32 func_001A2400;
extern s32 func_001A2448;
extern s32 func_001A2490;
extern s32 func_001A24D8;
void func_00191638(s32 *arg0, u8 *arg1)
{
    s32 temp_v0;

    *(s32 *)((u8 *)arg1 + 0x10) = func_00191A28(arg0, &func_001A2400);
    *(s32 *)((u8 *)arg1 + 0x14) = func_00191A28(arg0, &func_001A2448);
    temp_v0 = func_00191A28(arg0, &func_001A2490);
    *(s32 *)((u8 *)arg1 + 0x18) = temp_v0;
    if (temp_v0 == -1) {
        *(s32 *)((u8 *)arg1 + 0x18) = 2;
    }
    *(s32 *)((u8 *)arg1 + 0x1C) = func_00191A28(arg0, &func_001A24D8);
}
