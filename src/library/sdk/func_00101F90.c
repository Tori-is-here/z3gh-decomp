/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libdma_00101CD8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00101868();
s32 func_00101F90(u32 *arg0, s32 arg1)
{
    if (arg1 == 1) {
        return ((u32)*arg0 >> 8) & 1;
    }
    func_00101868();
    return 0;
}
