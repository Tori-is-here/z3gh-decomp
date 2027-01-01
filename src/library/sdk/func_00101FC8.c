/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libdma_00101CD8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_001018D8();
s32 func_00101FC8(u8 *arg0, u32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    if (arg2 == 1) {
        return (u32) * (u32 *)((u8 *)arg0 + 0x10) < arg1;
    }
    func_001018D8(arg0, arg1, arg3, arg3, arg4, arg5, arg6, arg7);
    return 0;
}
