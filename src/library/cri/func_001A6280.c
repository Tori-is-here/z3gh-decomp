/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* IntrNest_leave: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/0032afb0.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

extern volatile int D_003DF334;
extern int D_003DF338;
extern unsigned int D_003DF33C;
extern volatile unsigned int *D_0041F740[];
void func_001A6280(void)
{
    D_003DF334--;
    if (D_003DF334 == 0 && D_003DF338 != -1 && (D_003DF33C & 0xC7) != 0x82)
        *D_0041F740[D_003DF338] = D_003DF33C ^ 0xC00;
    if (D_003DF334 < 0)
        D_003DF334 = 0;
}
