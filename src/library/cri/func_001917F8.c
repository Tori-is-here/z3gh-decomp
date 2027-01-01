/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00191A60();
extern s32 func_001A29A0;
extern s32 func_001A2A08;
extern s32 func_001A2A88;
extern s32 func_001A2AF0;
void func_001917F8(s32 *arg0, s32 arg1, u8 *arg2)
{
    if (arg1 != 0) {
        *(s32 *)((u8 *)arg2 + 0) = func_00191A60(arg0, arg1, &func_001A29A0);
        *(s32 *)((u8 *)arg2 + 4) = func_00191A60(arg0, arg1, &func_001A2A08);
        *(s32 *)((u8 *)arg2 + 8) = func_00191A60(arg0, arg1, &func_001A2A88);
        *(s32 *)((u8 *)arg2 + 0xC) = func_00191A60(arg0, arg1, &func_001A2AF0);
    }
}
