/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* fn_12_21864: from https://github.com/karamzov123/fzero-gx-decomp (src/rel/movie_module/fn_12_21864.c, CC0-1.0); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

extern int func_0019E0E8(void *arg, int value);
extern int func_001A07E0(void *arg, int a, int b, int c, int d);
int func_0018E6F8(void *arg)
{
    int temp;
    int result;
    if (func_0019E0E8(arg, 6) == 0) {
        return 0;
    }
    temp = func_001A07E0(arg, 3, 5, 0, 0);
    result = 0;
    if (temp != 0) {
        result = temp;
    }
    return result;
}
