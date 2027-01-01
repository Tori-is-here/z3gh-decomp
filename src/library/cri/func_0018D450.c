/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* func_0034A6F8: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/0032f938.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

void *func_0018E2C8(char *self);
int func_0018D450(int a0, int *a1, int *a2)
{
    int *r = func_0018E2C8(a0);
    if (r == 0)
        return -1;
    *a1 = r[3];
    *a2 = r[4];
    return 0;
}
