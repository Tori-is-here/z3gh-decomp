/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* func_0034EB28: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/00323a00.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

extern int func_00192EE0(int a0, int a1, int a2, int a3);
int func_00192920(int a0, int (*a1)(int, int), int a2, int a3, int a4, int a5)
{
    int r;
    r = func_00192EE0(a0, a4, a5, a3);
    if (r == 1) {
        if (a1) {
            a1(a2, a3);
        }
    }
    return r;
}
