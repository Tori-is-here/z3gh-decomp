/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_0010BE70.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* func_003B1EE0: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/003b1ee0.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

extern int func_0010C048(void *cb, void *state, int a, int b, void *ap);
extern int func_0010CD60();
typedef void *va_list;
int func_0010CE90(int a0, int a1, int a2, ...)
{
    int state;
    va_list ap;
    state = a0;
    (ap = (void *)((char *)__builtin_next_arg(a2) - 0x28));
    return func_0010C048((void *)func_0010CD60, &state, a1, a2, ap);
}
