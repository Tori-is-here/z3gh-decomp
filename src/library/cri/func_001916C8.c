/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00191A28();
extern s32 func_001A2608;
extern s32 func_001A2650;
extern s32 func_001A2698;
extern s32 func_001A26E0;
extern s32 func_001A2790;
extern s32 func_001A27D8;
extern s32 func_001A2820;
void func_001916C8(s32 *arg0, u8 *arg1)
{
    *(s32 *)((u8 *)arg1 + 0) = func_00191A28(arg0, &func_001A2608);
    *(s32 *)((u8 *)arg1 + 4) = func_00191A28(arg0, &func_001A2650);
    *(s32 *)((u8 *)arg1 + 8) = func_00191A28(arg0, &func_001A2698);
    *(s32 *)((u8 *)arg1 + 0xC) = func_00191A28(arg0, &func_001A26E0);
    *(s32 *)((u8 *)arg1 + 0x10) = func_00191A28(arg0, &func_001A2790);
    *(s32 *)((u8 *)arg1 + 0x14) = func_00191A28(arg0, &func_001A27D8);
    *(s32 *)((u8 *)arg1 + 0x18) = func_00191A28(arg0, &func_001A2820);
}
