/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_00111C50.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* func_003B6240: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/0039c390.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

extern int sceSifGetReg(int reg);
extern void func_0010A6E0(void);
extern void func_001164A8(int a0, int a1);
int func_00113940(void)
{
    if (sceSifGetReg(4) & 0x40000) {
        func_0010A6E0();
        func_001164A8(1, 1);
        func_001164A8(0, 1);
        return 1;
    }
    return 0;
}
