/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_001563B0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* func_00325DF0: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/00324eb0.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

extern volatile int D_003BC54C;
extern volatile int D_003BC550;
extern void func_00158588(int thid);
extern int func_00158A90(void);
extern int func_001585F0(int tid);
void func_00159488(void)
{
    if (func_001585F0(D_003BC54C) == D_003BC54C) {
        func_00158588(D_003BC54C);
    }
    if (func_00158A90() == 1) {
        if (func_001585F0(D_003BC550) == D_003BC550) {
            func_00158588(D_003BC550);
        }
    }
}
