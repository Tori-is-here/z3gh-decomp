/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* fn_12_217F8: from https://github.com/karamzov123/fzero-gx-decomp (src/rel/movie_module/fn_12_217F8.c, CC0-1.0); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

extern int func_0019E0E8(int arg0, int arg1);
extern int func_001A07E0(int arg0, int arg1, int arg2, int arg3, int arg4);
int func_0018E740(int arg0)
{
    int result;
    int value;
    if (func_0019E0E8(arg0, 6) == 0) {
        return 0;
    }
    value = func_001A07E0(arg0, 3, 6, 0, 0);
    result = 0;
    if (value != 0) {
        result = value;
    }
    return result;
}
