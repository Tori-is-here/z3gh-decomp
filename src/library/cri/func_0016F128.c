/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sj.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* fn_80057B5C: from https://github.com/karamzov123/fzero-gx-decomp (src/dol/fn_80057B5C.c, CC0-1.0); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

extern u32 memset(u32, u32, u32);
void func_0016F128(u32 arg0)
{
    if (arg0 != 0) {
        memset(arg0, 0, 36);
        *(u32 *)((u8 *)arg0 + 4) = 0;
    }
}
