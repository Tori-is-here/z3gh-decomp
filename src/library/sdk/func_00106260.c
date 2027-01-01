/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg_00104BE8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00104728();
s32 func_00106898();
void func_00106260(u8 *arg0)
{
    *(s32 *)((u8 *)arg0 + 0xFC) = 0;
    *(s32 *)((u8 *)arg0 + 0x864) = 1;
    *(s32 *)((u8 *)arg0 + 0x85C) = (s32)(*(s32 *)((u8 *)arg0 + 0x860) + 1);
    func_00104728(arg0, (u8 *)1);
    func_00104728(arg0, 5);
    func_00104728(arg0, 6);
    func_00104728(arg0, 1);
    func_00104728(arg0, 6);
    func_00104728(arg0, 6);
    *(s32 *)((u8 *)arg0 + 0x1B4) = func_00104728(arg0, 1);
    *(s32 *)((u8 *)arg0 + 0x1B8) = func_00104728(arg0, 1);
    func_00106898(arg0);
}
