/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_00113B88.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* supplement_crt0: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/003b0268.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

extern int CreateSema(struct SemaParam *p);
extern char D_00414FD0[];
extern char D_00414FE0[];
extern int D_003A3750;
extern int D_003A3754;
struct SemaParam {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
};
void func_00114388(void)
{
    struct SemaParam s1;
    struct SemaParam s2;

    s1.maxCount = 1;
    s1.initCount = 1;
    s1.option = (unsigned int)D_00414FD0;
    s2.maxCount = 1;
    s2.initCount = 1;
    s2.option = (unsigned int)D_00414FE0;
    D_003A3750 = CreateSema(&s1);
    D_003A3754 = CreateSema(&s2);
}
