/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_001563B0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_001574C8();
s32 func_00160A70();
extern s32 D_003BC5B8;
s32 func_001595F8(void)
{
    if (D_003BC5B8 == 0) {
        D_003BC5B8 = 1;
        func_00160A70();
        func_001574C8();
        D_003BC5B8 = 0;
    }
    return 0;
}
