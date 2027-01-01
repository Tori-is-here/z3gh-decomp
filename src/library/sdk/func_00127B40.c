/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libc_00126B70.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 fflush();
s32 func_00127B40(u8 *arg0)
{
    if ((*(u16 *)((u8 *)arg0 + 0xC) & 9) == 9) {
        return fflush();
    }
    return 0;
}
