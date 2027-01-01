/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_0010BE70.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* _sceSnprintf_pf: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/003b0268.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

extern int func_0010C048(void *cb, void *state, int a, int b, void *ap);
typedef void *va_list;
int func_0010CE08(void *cb, void *state, int *pn, int fmt, ...)
{
    int n;
    va_list ap;
    (ap = (void *)((char *)__builtin_next_arg(fmt) - 0x20));
    n = func_0010C048(cb, state, *pn, fmt, ap);
    *pn = *pn - n;
    return n;
}
