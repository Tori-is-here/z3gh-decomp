/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmc.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 DeleteSema(s32);
s32 func_0011A658(s32, s32, s32);
extern s32 D_003A634C;
extern s32 D_003A6350;
s32 func_00119E30(void)
{
    if (D_003A634C >= 0) {
        func_0011A658(0, 0, 0);
        DeleteSema(D_003A634C);
        D_003A634C = -1;
        DeleteSema(D_003A6350);
    }
    return 1;
}
