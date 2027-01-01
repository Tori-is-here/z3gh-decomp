/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* fn_12_34F04: from https://github.com/karamzov123/fzero-gx-decomp (src/rel/movie_module/fn_12_34F04.c, CC0-1.0); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

extern u32 func_0015E318(u32, u32);
extern u32 func_0015E008(u32, u32, u32, u32, u32);
extern void func_0015E0B8(void *);
void func_0018C7B8(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4)
{
    func_0015E0B8((void *)arg0);
    func_0015E008(arg0, arg1, arg2, arg3, arg4);
    func_0015E318(arg0, arg4);
}
