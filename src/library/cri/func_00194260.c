/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* fn_12_2A55C: from https://github.com/karamzov123/fzero-gx-decomp (src/rel/movie_module/fn_12_2A55C.c, CC0-1.0); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

extern int func_00191F78(void *arg0, void *arg1);
extern int func_00191D58(int arg0, u32 arg1);
extern int func_00198EA0(void *arg0);
int func_00194260(void *arg0, int *arg1)
{
    *arg1 = 0;
    if (func_00191F78(arg0, arg1)) {
        return func_00191D58(0, 0xff000182);
    }
    *arg1 = func_00198EA0(arg0);
    return 0;
}
