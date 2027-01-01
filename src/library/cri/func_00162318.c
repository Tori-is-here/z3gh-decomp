/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx/fz_fn_800068F4.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/karamzov123/fzero-gx-decomp (src/dol/fn_800068F4.c, CC0-1.0); compiled with ee-gcc 2.96 -O2 -G0. */
#include "common.h"

extern u32 D_003C79B0;
u32 func_00162318(u32 value)
{
    u32 old_value = D_003C79B0;
    D_003C79B0 = value;
    return old_value;
}
