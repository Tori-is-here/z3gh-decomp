/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg_00104BE8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00104728();
void func_00106C58(u8 *arg0)
{
    func_00104728(arg0, (u8 *)3);
    if (func_00104728(arg0, 1) != 0) {
        func_00104728(arg0, 8);
        func_00104728(arg0, 8);
        *(s32 *)((u8 *)arg0 + 0x154) = func_00104728(arg0, 8);
    }
    *(s32 *)((u8 *)arg0 + 0x158) = func_00104728(arg0, 0xE);
    func_00104728(arg0, 1);
    *(s32 *)((u8 *)arg0 + 0x15C) = func_00104728(arg0, 0xE);
}
