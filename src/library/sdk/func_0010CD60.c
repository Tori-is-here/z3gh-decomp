/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_0010BE70.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* func_003B1DE8: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/003b0268.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

int func_0010CD60(char **pp, int *pn, int c)
{
    char *p;
    if (*pn == 0)
        return 1;
    if (c < 0x100) {
        if (*pn == 1)
            c = 0;
        p = *pp;
        *p = c;
        p = p + 1;
        *pn = *pn - 1;
        *pp = p;
        return 1;
    }
    **pp = 0;
    return 0;
}
