/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/ps2rna.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* func_00338418: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/00323a00.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

extern int D_003D08D8;
extern int D_003D08D0;
int func_0016E648(int *a0)
{
    int r;
    int *tmp;
    int *obj;
    int *vt;
    if (D_003D08D8 == 1) {
        if (D_003D08D0 <= 0) {
            return 0;
        }
    }
    tmp = *(int **)((char *)a0 + 8);
    obj = *(int **)((char *)tmp + 8);
    vt = *(int **)obj;
    r = ((int (*)(int *, int))vt[9])(obj, 0);
    return r / 2;
}
