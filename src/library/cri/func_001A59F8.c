/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* func_00360740: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/00331ce0.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

extern int D_003DF318;
extern int *volatile D_0044AA70;
extern int *func_001A5A48(void);
void func_001A59F8(void)
{
    if (D_003DF318 <= 0) {
        D_0044AA70 = func_001A5A48();
        D_003DF318 = D_003DF318 + 1;
    }
}
