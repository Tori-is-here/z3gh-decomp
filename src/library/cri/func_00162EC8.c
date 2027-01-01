/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_001619A0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* fn_8004E278: from https://github.com/karamzov123/fzero-gx-decomp (src/dol/fn_8004E278.c, CC0-1.0); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

extern u32 memset(u32, u32, u32);
struct fn_8004E278_Arg0 {
    u32 unk_0;
};
void func_00162EC8(struct fn_8004E278_Arg0 *arg0)
{
    if ((u32)arg0 != 0) {
        arg0->unk_0 = 0;
        memset((u32)arg0, 0, 60);
    }
}
