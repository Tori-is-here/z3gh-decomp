/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx/fz_fn_80008F60.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/karamzov123/fzero-gx-decomp (src/dol/fn_80008F60.c, CC0-1.0); compiled with ee-gcc 2.96 -O2 -G0. */
#include "common.h"

extern u32 func_00157690(void);
extern u32 D_003BB400;
void func_00157810(void)
{
    D_003BB400 = 0;
    func_00157690();
}
